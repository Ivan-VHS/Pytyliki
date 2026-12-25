#include "softgpu_cpu.h"

#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && (_M_IX86_FP >= 2))
#include <emmintrin.h>
#elif defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#endif

#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <intrin.h>
#else
#include <pthread.h>
#include <sched.h>
#include <unistd.h>
#endif

typedef struct {
    atomic_int gate;
    pl_sg_range_fn callback;
    void *user_data;
    size_t begin;
    size_t end;
} pl_sg_worker_job;

#if defined(_WIN32)
typedef HANDLE pl_sg_thread;
static DWORD WINAPI pl_sg_worker_entry(LPVOID opaque) {
    pl_sg_worker_job *job = (pl_sg_worker_job *)opaque;
    int state;
    while ((state = atomic_load_explicit(&job->gate, memory_order_acquire)) == 0) {
        SwitchToThread();
    }
    if (state > 0) {
        job->callback(job->begin, job->end, job->user_data);
    }
    return 0;
}
#else
typedef pthread_t pl_sg_thread;
static void *pl_sg_worker_entry(void *opaque) {
    pl_sg_worker_job *job = (pl_sg_worker_job *)opaque;
    int state;
    while ((state = atomic_load_explicit(&job->gate, memory_order_acquire)) == 0) {
        (void)sched_yield();
    }
    if (state > 0) {
        job->callback(job->begin, job->end, job->user_data);
    }
    return NULL;
}
#endif

static uint32_t pl_sg_processor_count(void) {
#if defined(_WIN32)
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return info.dwNumberOfProcessors == 0u ? 1u : info.dwNumberOfProcessors;
#else
    long count = sysconf(_SC_NPROCESSORS_ONLN);
    return count < 1 ? 1u : (uint32_t)count;
#endif
}

static uint32_t pl_sg_cpu_features(void) {
    uint32_t features = 0u;
#if defined(_M_X64) || (defined(_M_IX86_FP) && (_M_IX86_FP >= 2)) || defined(__SSE2__)
    features |= PL_SG_CPU_SSE2;
#endif
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
    features |= PL_SG_CPU_NEON;
#endif
#if defined(__GNUC__) || defined(__clang__)
#if defined(__i386__) || defined(__x86_64__)
    __builtin_cpu_init();
    if (__builtin_cpu_supports("avx2")) {
        features |= PL_SG_CPU_AVX2;
    }
#endif
#elif defined(_WIN32) && (defined(_M_X64) || defined(_M_IX86))
    int registers[4] = {0, 0, 0, 0};
    __cpuid(registers, 1);
    if ((registers[2] & (1 << 27)) != 0 &&
        (registers[2] & (1 << 28)) != 0 &&
        (_xgetbv(0) & 0x6) == 0x6) {
        __cpuidex(registers, 7, 0);
        if ((registers[1] & (1 << 5)) != 0) {
            features |= PL_SG_CPU_AVX2;
        }
    }
#endif
    return features;
}

pl_sg_status pl_sg_cpu_query(pl_sg_cpu_info *info) {
    uint32_t processors;
    if (info == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    processors = pl_sg_processor_count();
    (void)memset(info, 0, sizeof(*info));
    info->feature_bits = pl_sg_cpu_features();
    info->logical_processors = processors;
    info->recommended_workers = processors > PL_SG_CPU_MAX_WORKERS
        ? PL_SG_CPU_MAX_WORKERS : processors;
    if (info->recommended_workers == 0u) {
        info->recommended_workers = 1u;
    }
    return PL_SG_OK;
}

pl_sg_status pl_sg_parallel_for(size_t count, size_t grain,
                                uint32_t worker_limit,
                                pl_sg_range_fn callback,
                                void *user_data,
                                uint32_t *workers_used) {
    pl_sg_cpu_info cpu;
    pl_sg_worker_job *jobs = NULL;
    pl_sg_thread *threads = NULL;
    uint32_t workers;
    uint32_t created = 0u;
    uint32_t i;
    size_t chunk;
    int create_failed = 0;

    if (workers_used != NULL) {
        *workers_used = 0u;
    }
    if (count == 0u || callback == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    if (grain == 0u) {
        grain = 1u;
    }
    if (pl_sg_cpu_query(&cpu) != PL_SG_OK) {
        return PL_SG_ERR_ARGUMENT;
    }
    workers = worker_limit == 0u ? cpu.recommended_workers : worker_limit;
    if (workers == 0u) {
        workers = 1u;
    }
    if (workers > PL_SG_CPU_MAX_WORKERS) {
        workers = PL_SG_CPU_MAX_WORKERS;
    }
    if (workers > (uint32_t)(count / grain + ((count % grain) != 0u))) {
        size_t required = count / grain + ((count % grain) != 0u);
        workers = required > UINT32_MAX ? UINT32_MAX : (uint32_t)required;
    }
    if (workers < 2u) {
        callback(0u, count, user_data);
        if (workers_used != NULL) {
            *workers_used = 1u;
        }
        return PL_SG_OK;
    }

    jobs = (pl_sg_worker_job *)calloc((size_t)workers, sizeof(*jobs));
    threads = (pl_sg_thread *)calloc((size_t)(workers - 1u), sizeof(*threads));
    if (jobs == NULL || threads == NULL) {
        free(jobs);
        free(threads);
        callback(0u, count, user_data);
        if (workers_used != NULL) {
            *workers_used = 1u;
        }
        return PL_SG_OK;
    }

    chunk = count / (size_t)workers;
    if (count % (size_t)workers != 0u) {
        chunk += 1u;
    }
    for (i = 0u; i < workers; ++i) {
        size_t begin = (size_t)i * chunk;
        size_t end;
        if (begin > count) {
            begin = count;
        }
        end = chunk > count - begin ? count : begin + chunk;
        atomic_init(&jobs[i].gate, 0);
        jobs[i].callback = callback;
        jobs[i].user_data = user_data;
        jobs[i].begin = begin;
        jobs[i].end = end;
    }

    for (i = 1u; i < workers; ++i) {
#if defined(_WIN32)
        threads[i - 1u] = CreateThread(NULL, 0u, pl_sg_worker_entry,
                                       &jobs[i], 0u, NULL);
        if (threads[i - 1u] == NULL) {
            create_failed = 1;
            break;
        }
#else
        if (pthread_create(&threads[i - 1u], NULL, pl_sg_worker_entry,
                           &jobs[i]) != 0) {
            create_failed = 1;
            break;
        }
#endif
        created += 1u;
    }

    if (create_failed) {
        for (i = 0u; i < workers; ++i) {
            atomic_store_explicit(&jobs[i].gate, -1, memory_order_release);
        }
        for (i = 0u; i < created; ++i) {
#if defined(_WIN32)
            (void)WaitForSingleObject(threads[i], INFINITE);
            (void)CloseHandle(threads[i]);
#else
            (void)pthread_join(threads[i], NULL);
#endif
        }
        free(threads);
        free(jobs);
        callback(0u, count, user_data);
        if (workers_used != NULL) {
            *workers_used = 1u;
        }
        return PL_SG_OK;
    }

    for (i = 1u; i < workers; ++i) {
        atomic_store_explicit(&jobs[i].gate, 1, memory_order_release);
    }
    callback(jobs[0].begin, jobs[0].end, user_data);

    for (i = 0u; i < created; ++i) {
#if defined(_WIN32)
        (void)WaitForSingleObject(threads[i], INFINITE);
        (void)CloseHandle(threads[i]);
#else
        (void)pthread_join(threads[i], NULL);
#endif
    }
    if (workers_used != NULL) {
        *workers_used = created + 1u;
    }
    free(threads);
    free(jobs);
    return PL_SG_OK;
}

#if (defined(__GNUC__) || defined(__clang__)) && \
    (defined(__i386__) || defined(__x86_64__))
__attribute__((target("avx2")))
#endif
void pl_sg_avx2_vector_add_f32(float *destination, const float *left,
                               const float *right, size_t count);

#if !defined(__i386__) && !defined(__x86_64__) && \
    !defined(_M_IX86) && !defined(_M_X64)
void pl_sg_avx2_vector_add_f32(float *destination, const float *left,
                               const float *right, size_t count) {
    size_t i;
    for (i = 0u; i < count; ++i) {
        destination[i] = left[i] + right[i];
    }
}
#endif

void pl_sg_simd_vector_add_f32(float *destination, const float *left,
                               const float *right, size_t count) {
    size_t i = 0u;
    const uint32_t features = pl_sg_cpu_features();
    if ((features & PL_SG_CPU_AVX2) != 0u) {
        pl_sg_avx2_vector_add_f32(destination, left, right, count);
        return;
    }
#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && (_M_IX86_FP >= 2))
    {
        size_t simd_count = count - (count % 4u);
        for (; i < simd_count; i += 4u) {
            __m128 a = _mm_loadu_ps(left + i);
            __m128 b = _mm_loadu_ps(right + i);
            _mm_storeu_ps(destination + i, _mm_add_ps(a, b));
        }
    }
#elif defined(__ARM_NEON) || defined(__ARM_NEON__)
    {
        size_t simd_count = count - (count % 4u);
        for (; i < simd_count; i += 4u) {
            float32x4_t a = vld1q_f32(left + i);
            float32x4_t b = vld1q_f32(right + i);
            vst1q_f32(destination + i, vaddq_f32(a, b));
        }
    }
#endif
    for (; i < count; ++i) {
        destination[i] = left[i] + right[i];
    }
}
