#ifndef PYTYLIKI_PROCESSOR_ARCH_H
#define PYTYLIKI_PROCESSOR_ARCH_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PL_TR_ARCH_OK = 0,
    PL_TR_ARCH_INVALID_ARGUMENT = -1,
    PL_TR_ARCH_UNSUPPORTED = -2,
    PL_TR_ARCH_FEATURE_UNAVAILABLE = -3
};

#define PL_TR_ARCH_FEATURE_CPUID (UINT32_C(1) << 0)
#define PL_TR_ARCH_FEATURE_CPU_RELAX (UINT32_C(1) << 1)

/* Read-only CPUID leaf 1 values on supported x86-64 native Assembly builds.
 * Outputs are zeroed on a valid request when the target has no Assembly
 * implementation. Invalid output pointers leave the other output untouched. */
int pl_tr_arch_cpuid_leaf1(
    uint32_t *signature,
    uint32_t *initial_apic_id
);

/* Processor spin-loop hint selected for the configured target. When there is
 * no target Assembly implementation this remains a compiler-only barrier. */
void pl_tr_arch_cpu_relax(void);

/* Reports the Assembly entry points linked into this build. */
uint32_t pl_tr_arch_assembly_features(void);

#ifdef __cplusplus
}
#endif

#endif
