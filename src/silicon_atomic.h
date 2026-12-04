#ifndef PYTYLIKI_SILICON_ATOMIC_H
#define PYTYLIKI_SILICON_ATOMIC_H

#include <stdint.h>

/*
 * The fault journal needs only 32-bit counters and acquire/release ordering.
 * MSVC's C compiler has incomplete C11 <stdatomic.h> support in the supported
 * workstation toolchain, so map this narrow contract to Interlocked intrinsics.
 * Other C11 compilers use the standard atomics implementation.
 */
#if defined(_MSC_VER) && !defined(__clang__)
#include <intrin.h>
typedef volatile long pl_silicon_atomic_uint;

static inline void pl_silicon_atomic_init(pl_silicon_atomic_uint *object,
                                          uint32_t value) {
    (void)_InterlockedExchange(object, (long)value);
}

static inline uint32_t pl_silicon_atomic_load_relaxed(
    const pl_silicon_atomic_uint *object) {
    return (uint32_t)_InterlockedCompareExchange(
        (volatile long *)object, 0, 0);
}

static inline uint32_t pl_silicon_atomic_load_acquire(
    const pl_silicon_atomic_uint *object) {
    return (uint32_t)_InterlockedCompareExchange(
        (volatile long *)object, 0, 0);
}

static inline uint32_t pl_silicon_atomic_load(
    const pl_silicon_atomic_uint *object) {
    return pl_silicon_atomic_load_acquire(object);
}

static inline uint32_t pl_silicon_atomic_fetch_add_relaxed(
    pl_silicon_atomic_uint *object, uint32_t value) {
    return (uint32_t)_InterlockedExchangeAdd(object, (long)value);
}

static inline void pl_silicon_atomic_store_release(
    pl_silicon_atomic_uint *object, uint32_t value) {
    (void)_InterlockedExchange(object, (long)value);
}
#else
#include <stdatomic.h>
typedef atomic_uint pl_silicon_atomic_uint;

static inline void pl_silicon_atomic_init(pl_silicon_atomic_uint *object,
                                          uint32_t value) {
    atomic_init(object, value);
}

static inline uint32_t pl_silicon_atomic_load_relaxed(
    const pl_silicon_atomic_uint *object) {
    return atomic_load_explicit(object, memory_order_relaxed);
}

static inline uint32_t pl_silicon_atomic_load_acquire(
    const pl_silicon_atomic_uint *object) {
    return atomic_load_explicit(object, memory_order_acquire);
}

static inline uint32_t pl_silicon_atomic_load(
    const pl_silicon_atomic_uint *object) {
    return atomic_load_explicit(object, memory_order_seq_cst);
}

static inline uint32_t pl_silicon_atomic_fetch_add_relaxed(
    pl_silicon_atomic_uint *object, uint32_t value) {
    return atomic_fetch_add_explicit(object, value, memory_order_relaxed);
}

static inline void pl_silicon_atomic_store_release(
    pl_silicon_atomic_uint *object, uint32_t value) {
    atomic_store_explicit(object, value, memory_order_release);
}
#endif

#endif
