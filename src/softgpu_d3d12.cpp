#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl/client.h>

#include "softgpu_d3d12.h"

#include <algorithm>
#include <cstring>
#include <new>

using Microsoft::WRL::ComPtr;

struct pl_sg_d3d12_device {
    ComPtr<IDXGIFactory4> factory;
    ComPtr<IDXGIAdapter1> adapter;
    ComPtr<ID3D12Device> device;
    ComPtr<ID3D12CommandQueue> queue;
    ComPtr<ID3D12Fence> fence;
    HANDLE fence_event = nullptr;
    UINT64 fence_value = 0;
    bool warp = false;
};

struct pl_sg_d3d12_buffer {
    ComPtr<ID3D12Resource> resource;
    UINT64 size = 0;
    D3D12_RESOURCE_STATES state = D3D12_RESOURCE_STATE_COMMON;
};

static pl_sg_status pl_sg_d3d12_wait(pl_sg_d3d12_device *device) {
    if (device == nullptr || device->queue == nullptr ||
        device->fence == nullptr || device->fence_event == nullptr) {
        return PL_SG_ERR_ARGUMENT;
    }
    const UINT64 target = ++device->fence_value;
    if (FAILED(device->queue->Signal(device->fence.Get(), target))) {
        return PL_SG_ERR_DEVICE;
    }
    if (device->fence->GetCompletedValue() < target) {
        if (FAILED(device->fence->SetEventOnCompletion(target, device->fence_event))) {
            return PL_SG_ERR_DEVICE;
        }
        if (WaitForSingleObject(device->fence_event, INFINITE) != WAIT_OBJECT_0) {
            return PL_SG_ERR_DEVICE;
        }
    }
    return PL_SG_OK;
}

static pl_sg_status pl_sg_d3d12_submit_copy(
    pl_sg_d3d12_device *device,
    pl_sg_d3d12_buffer *target,
    ID3D12Resource *staging,
    UINT64 bytes,
    bool upload) {
    ComPtr<ID3D12CommandAllocator> allocator;
    ComPtr<ID3D12GraphicsCommandList> list;
    if (FAILED(device->device->CreateCommandAllocator(
            D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&allocator)))) {
        return PL_SG_ERR_DEVICE;
    }
    if (FAILED(device->device->CreateCommandList(
            0, D3D12_COMMAND_LIST_TYPE_DIRECT, allocator.Get(), nullptr,
            IID_PPV_ARGS(&list)))) {
        return PL_SG_ERR_DEVICE;
    }
    const D3D12_RESOURCE_STATES before = target->state;
    const D3D12_RESOURCE_STATES copy_state = upload
        ? D3D12_RESOURCE_STATE_COPY_DEST
        : D3D12_RESOURCE_STATE_COPY_SOURCE;
    D3D12_RESOURCE_BARRIER barrier = {};
    barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barrier.Transition.pResource = target->resource.Get();
    barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    barrier.Transition.StateBefore = before;
    barrier.Transition.StateAfter = copy_state;
    list->ResourceBarrier(1, &barrier);
    if (upload) {
        list->CopyBufferRegion(target->resource.Get(), 0, staging, 0, bytes);
    } else {
        list->CopyBufferRegion(staging, 0, target->resource.Get(), 0, bytes);
    }
    barrier.Transition.StateBefore = copy_state;
    barrier.Transition.StateAfter = before;
    list->ResourceBarrier(1, &barrier);
    if (FAILED(list->Close())) {
        return PL_SG_ERR_DEVICE;
    }
    ID3D12CommandList *command_lists[] = {list.Get()};
    device->queue->ExecuteCommandLists(1, command_lists);
    return pl_sg_d3d12_wait(device);
}

pl_sg_status pl_sg_d3d12_device_open(int prefer_warp,
                                     int allow_warp_fallback,
                                     pl_sg_d3d12_device **device,
                                     pl_sg_d3d12_device_info *info) {
    if (device == nullptr || info == nullptr ||
        (prefer_warp != 0 && prefer_warp != 1) ||
        (allow_warp_fallback != 0 && allow_warp_fallback != 1)) {
        return PL_SG_ERR_ARGUMENT;
    }
    *device = nullptr;
    std::memset(info, 0, sizeof(*info));
    auto *created = new (std::nothrow) pl_sg_d3d12_device();
    if (created == nullptr) {
        return PL_SG_ERR_BUDGET;
    }
    HRESULT hr = CreateDXGIFactory2(0, IID_PPV_ARGS(&created->factory));
    if (FAILED(hr)) {
        delete created;
        return PL_SG_ERR_UNSUPPORTED;
    }

    auto try_warp = [&]() -> HRESULT {
        ComPtr<IDXGIAdapter> warp_adapter;
        HRESULT local_hr = created->factory->EnumWarpAdapter(
            IID_PPV_ARGS(&warp_adapter));
        if (FAILED(local_hr)) {
            return local_hr;
        }
        local_hr = warp_adapter.As(&created->adapter);
        if (FAILED(local_hr)) {
            return local_hr;
        }
        created->warp = true;
        return S_OK;
    };

    if (prefer_warp != 0) {
        hr = try_warp();
    } else {
        for (UINT index = 0; ; ++index) {
            ComPtr<IDXGIAdapter1> candidate;
            DXGI_ADAPTER_DESC1 desc = {};
            hr = created->factory->EnumAdapters1(index, &candidate);
            if (hr == DXGI_ERROR_NOT_FOUND) {
                break;
            }
            if (FAILED(hr)) {
                break;
            }
            if (FAILED(candidate->GetDesc1(&desc)) ||
                (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) != 0) {
                continue;
            }
            ComPtr<ID3D12Device> probe;
            if (SUCCEEDED(D3D12CreateDevice(candidate.Get(),
                    D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&probe)))) {
                created->adapter = candidate;
                hr = S_OK;
                break;
            }
        }
        if (created->adapter == nullptr &&
            (allow_warp_fallback != 0 || hr == DXGI_ERROR_NOT_FOUND)) {
            hr = try_warp();
        }
    }
    if (FAILED(hr) || created->adapter == nullptr) {
        delete created;
        return PL_SG_ERR_UNSUPPORTED;
    }

    if (FAILED(D3D12CreateDevice(created->adapter.Get(),
            D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&created->device)))) {
        delete created;
        return PL_SG_ERR_UNSUPPORTED;
    }

    D3D12_COMMAND_QUEUE_DESC queue_desc = {};
    queue_desc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    if (FAILED(created->device->CreateCommandQueue(
            &queue_desc, IID_PPV_ARGS(&created->queue))) ||
        FAILED(created->device->CreateFence(
            0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&created->fence)))) {
        delete created;
        return PL_SG_ERR_DEVICE;
    }
    created->fence_event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (created->fence_event == nullptr) {
        delete created;
        return PL_SG_ERR_DEVICE;
    }

    DXGI_ADAPTER_DESC1 desc = {};
    if (SUCCEEDED(created->adapter->GetDesc1(&desc))) {
        std::wcsncpy(reinterpret_cast<wchar_t *>(info->adapter_name),
                     desc.Description, 0);
        WideCharToMultiByte(CP_UTF8, 0, desc.Description, -1,
                            info->adapter_name,
                            static_cast<int>(sizeof(info->adapter_name)),
                            nullptr, nullptr);
        info->dedicated_video_memory_bytes =
            static_cast<uint64_t>(desc.DedicatedVideoMemory);
        info->shared_system_memory_bytes =
            static_cast<uint64_t>(desc.SharedSystemMemory);
    }
    info->hardware_accelerated = created->warp ? 0u : 1u;
    info->warp_software_adapter = created->warp ? 1u : 0u;
    info->feature_level = static_cast<uint32_t>(D3D_FEATURE_LEVEL_11_0);
    *device = created;
    (void)pl_sg_d3d12_refresh_memory_info(created, info);
    return PL_SG_OK;
}

void pl_sg_d3d12_device_close(pl_sg_d3d12_device *device) {
    if (device == nullptr) {
        return;
    }
    (void)pl_sg_d3d12_wait(device);
    if (device->fence_event != nullptr) {
        CloseHandle(device->fence_event);
        device->fence_event = nullptr;
    }
    delete device;
}

pl_sg_status pl_sg_d3d12_buffer_create(pl_sg_d3d12_device *device,
                                       uint64_t size_bytes,
                                       pl_sg_d3d12_buffer **buffer) {
    if (device == nullptr || buffer == nullptr || size_bytes == 0u ||
        size_bytes > static_cast<uint64_t>(SIZE_MAX)) {
        return PL_SG_ERR_ARGUMENT;
    }
    *buffer = nullptr;
    auto *created = new (std::nothrow) pl_sg_d3d12_buffer();
    if (created == nullptr) {
        return PL_SG_ERR_BUDGET;
    }
    D3D12_HEAP_PROPERTIES heap = {};
    heap.Type = D3D12_HEAP_TYPE_DEFAULT;
    heap.CreationNodeMask = 1;
    heap.VisibleNodeMask = 1;
    D3D12_RESOURCE_DESC desc = {};
    desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    desc.Alignment = 0;
    desc.Width = size_bytes;
    desc.Height = 1;
    desc.DepthOrArraySize = 1;
    desc.MipLevels = 1;
    desc.Format = DXGI_FORMAT_UNKNOWN;
    desc.SampleDesc.Count = 1;
    desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    if (FAILED(device->device->CreateCommittedResource(
            &heap, D3D12_HEAP_FLAG_NONE, &desc,
            D3D12_RESOURCE_STATE_COMMON, nullptr,
            IID_PPV_ARGS(&created->resource)))) {
        delete created;
        return PL_SG_ERR_BUDGET;
    }
    created->size = size_bytes;
    *buffer = created;
    return PL_SG_OK;
}

void pl_sg_d3d12_buffer_destroy(pl_sg_d3d12_buffer *buffer) {
    delete buffer;
}

pl_sg_status pl_sg_d3d12_buffer_upload(pl_sg_d3d12_device *device,
                                       pl_sg_d3d12_buffer *buffer,
                                       const void *source, size_t bytes) {
    if (device == nullptr || buffer == nullptr || source == nullptr ||
        bytes == 0u || static_cast<UINT64>(bytes) > buffer->size) {
        return PL_SG_ERR_ARGUMENT;
    }
    D3D12_HEAP_PROPERTIES heap = {};
    heap.Type = D3D12_HEAP_TYPE_UPLOAD;
    heap.CreationNodeMask = 1;
    heap.VisibleNodeMask = 1;
    D3D12_RESOURCE_DESC desc = {};
    desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    desc.Width = bytes;
    desc.Height = 1;
    desc.DepthOrArraySize = 1;
    desc.MipLevels = 1;
    desc.SampleDesc.Count = 1;
    desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    ComPtr<ID3D12Resource> staging;
    if (FAILED(device->device->CreateCommittedResource(
            &heap, D3D12_HEAP_FLAG_NONE, &desc,
            D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
            IID_PPV_ARGS(&staging)))) {
        return PL_SG_ERR_BUDGET;
    }
    D3D12_RANGE read_range = {0, 0};
    void *mapped = nullptr;
    if (FAILED(staging->Map(0, &read_range, &mapped))) {
        return PL_SG_ERR_DEVICE;
    }
    std::memcpy(mapped, source, bytes);
    D3D12_RANGE written_range = {0, bytes};
    staging->Unmap(0, &written_range);
    return pl_sg_d3d12_submit_copy(device, buffer, staging.Get(),
                                   static_cast<UINT64>(bytes), true);
}

pl_sg_status pl_sg_d3d12_buffer_download(pl_sg_d3d12_device *device,
                                         pl_sg_d3d12_buffer *buffer,
                                         void *destination, size_t bytes) {
    if (device == nullptr || buffer == nullptr || destination == nullptr ||
        bytes == 0u || static_cast<UINT64>(bytes) > buffer->size) {
        return PL_SG_ERR_ARGUMENT;
    }
    D3D12_HEAP_PROPERTIES heap = {};
    heap.Type = D3D12_HEAP_TYPE_READBACK;
    heap.CreationNodeMask = 1;
    heap.VisibleNodeMask = 1;
    D3D12_RESOURCE_DESC desc = {};
    desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    desc.Width = bytes;
    desc.Height = 1;
    desc.DepthOrArraySize = 1;
    desc.MipLevels = 1;
    desc.SampleDesc.Count = 1;
    desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    ComPtr<ID3D12Resource> staging;
    if (FAILED(device->device->CreateCommittedResource(
            &heap, D3D12_HEAP_FLAG_NONE, &desc,
            D3D12_RESOURCE_STATE_COPY_DEST, nullptr,
            IID_PPV_ARGS(&staging)))) {
        return PL_SG_ERR_BUDGET;
    }
    const pl_sg_status copy_status = pl_sg_d3d12_submit_copy(
        device, buffer, staging.Get(), static_cast<UINT64>(bytes), false);
    if (copy_status != PL_SG_OK) {
        return copy_status;
    }
    D3D12_RANGE read_range = {0, bytes};
    void *mapped = nullptr;
    if (FAILED(staging->Map(0, &read_range, &mapped))) {
        return PL_SG_ERR_DEVICE;
    }
    std::memcpy(destination, mapped, bytes);
    D3D12_RANGE written_range = {0, 0};
    staging->Unmap(0, &written_range);
    return PL_SG_OK;
}

pl_sg_status pl_sg_d3d12_refresh_memory_info(pl_sg_d3d12_device *device,
                                             pl_sg_d3d12_device_info *info) {
    if (device == nullptr || info == nullptr) {
        return PL_SG_ERR_ARGUMENT;
    }
    ComPtr<IDXGIAdapter3> adapter3;
    if (FAILED(device->adapter.As(&adapter3))) {
        return PL_SG_ERR_UNSUPPORTED;
    }
    DXGI_QUERY_VIDEO_MEMORY_INFO memory = {};
    if (FAILED(adapter3->QueryVideoMemoryInfo(
            0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &memory))) {
        return PL_SG_ERR_DEVICE;
    }
    info->local_memory_budget_bytes = memory.Budget;
    info->local_memory_usage_bytes = memory.CurrentUsage;
    return PL_SG_OK;
}

