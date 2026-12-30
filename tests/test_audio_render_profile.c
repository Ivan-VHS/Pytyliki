#include "audio_render_profile.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static pl_audio_render_request request_for(pl_audio_workload workload) {
    pl_audio_render_request request;
    memset(&request, 0, sizeof(request));
    request.sample_rate = 48000u;
    request.channels = 2u;
    request.block_frames = 512u;
    request.maximum_workers = 12u;
    request.scratch_budget_bytes = UINT64_C(16) * UINT64_C(1024) * UINT64_C(1024);
    request.workload = workload;
    return request;
}

static void test_offline_profile_uses_verified_capabilities(void) {
    pl_processor_snapshot processor;
    pl_audio_render_profile profile;
    pl_audio_render_request request = request_for(PL_AUDIO_WORKLOAD_OFFLINE_VARIATIONS);
    memset(&processor, 0, sizeof(processor));
    memset(&profile, 0, sizeof(profile));
    processor.base.logical_cpus = 8u;
    processor.avx2 = 1u;

    assert(pl_audio_render_profile_select(&processor, NULL, &request, &profile) ==
           PL_AUDIO_PROFILE_OK);
    assert(profile.abi_version == PL_AUDIO_RENDER_PROFILE_ABI_VERSION);
    assert(profile.vector_hint == PL_AUDIO_VECTOR_AVX2);
    assert(profile.vector_width_f32 == 8u);
    assert(profile.recommended_workers == 8u);
    assert(profile.parallel_independent_variations == 1u);
    assert(profile.use_double_accumulation == 1u);
    assert(profile.deterministic_per_variation == 1u);
    assert(profile.vector_dispatch_requires_host_verification == 1u);
    assert(profile.estimated_scratch_bytes <= request.scratch_budget_bytes);
}

static void test_preview_stays_single_worker(void) {
    pl_processor_snapshot processor;
    pl_audio_render_profile profile;
    pl_audio_render_request request = request_for(PL_AUDIO_WORKLOAD_PREVIEW);
    memset(&processor, 0, sizeof(processor));
    memset(&profile, 0, sizeof(profile));
    processor.base.logical_cpus = 32u;
    processor.avx512f = 1u;

    assert(pl_audio_render_profile_select(&processor, NULL, &request, &profile) ==
           PL_AUDIO_PROFILE_OK);
    assert(profile.recommended_workers == 1u);
    assert(profile.parallel_independent_variations == 0u);
    assert(profile.use_double_accumulation == 0u);
    assert(profile.vector_hint == PL_AUDIO_VECTOR_AVX512F);
}

static void test_arm_neon_requires_explicit_capability_evidence(void) {
    pl_processor_snapshot processor;
    pl_processor_arm_capabilities arm;
    pl_audio_render_profile profile;
    pl_audio_render_request request = request_for(PL_AUDIO_WORKLOAD_OFFLINE_VARIATIONS);
    memset(&processor, 0, sizeof(processor));
    memset(&arm, 0, sizeof(arm));
    memset(&profile, 0, sizeof(profile));
    processor.base.logical_cpus = 4u;
    arm.neon_known = 1u;
    arm.neon = 1u;

    assert(pl_audio_render_profile_select(&processor, &arm, &request, &profile) ==
           PL_AUDIO_PROFILE_OK);
    assert(profile.vector_hint == PL_AUDIO_VECTOR_NEON);
    assert(profile.vector_width_f32 == 4u);
}

static void test_unknown_capabilities_fall_back_to_scalar(void) {
    pl_processor_snapshot processor;
    pl_audio_render_profile profile;
    pl_audio_render_request request = request_for(PL_AUDIO_WORKLOAD_OFFLINE_VARIATIONS);
    memset(&processor, 0, sizeof(processor));
    memset(&profile, 0, sizeof(profile));

    assert(pl_audio_render_profile_select(&processor, NULL, &request, &profile) ==
           PL_AUDIO_PROFILE_OK);
    assert(profile.vector_hint == PL_AUDIO_VECTOR_SCALAR);
    assert(profile.vector_width_f32 == 1u);
    assert(profile.recommended_workers == 1u);
}

static void test_invalid_or_unaffordable_requests_do_not_write_output(void) {
    pl_processor_snapshot processor;
    pl_audio_render_profile profile;
    pl_audio_render_request request = request_for(PL_AUDIO_WORKLOAD_PREVIEW);
    memset(&processor, 0, sizeof(processor));
    memset(&profile, 0x5a, sizeof(profile));
    pl_audio_render_profile before = profile;

    request.block_frames = 0u;
    assert(pl_audio_render_profile_select(&processor, NULL, &request, &profile) ==
           PL_AUDIO_PROFILE_INVALID_REQUEST);
    assert(memcmp(&profile, &before, sizeof(profile)) == 0);

    request = request_for(PL_AUDIO_WORKLOAD_PREVIEW);
    request.scratch_budget_bytes = 1u;
    assert(pl_audio_render_profile_select(&processor, NULL, &request, &profile) ==
           PL_AUDIO_PROFILE_INSUFFICIENT_MEMORY);
    assert(memcmp(&profile, &before, sizeof(profile)) == 0);

    assert(pl_audio_render_profile_select(NULL, NULL, &request, &profile) ==
           PL_AUDIO_PROFILE_INVALID_ARGUMENT);
}

int main(void) {
    test_offline_profile_uses_verified_capabilities();
    test_preview_stays_single_worker();
    test_arm_neon_requires_explicit_capability_evidence();
    test_unknown_capabilities_fall_back_to_scalar();
    test_invalid_or_unaffordable_requests_do_not_write_output();
    puts("Pytyliki audio render profile tests passed");
    return 0;
}
