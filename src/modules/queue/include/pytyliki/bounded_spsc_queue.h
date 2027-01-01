#ifndef PYTYLIKI_BOUNDED_SPSC_QUEUE_H
#define PYTYLIKI_BOUNDED_SPSC_QUEUE_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Bounded single-producer/single-consumer pointer queue.
 * The caller owns the slot array and every queued payload. The queue never
 * allocates, frees, blocks, drops, or overwrites a queued item.
 */
typedef enum {
    PL_SPSC_QUEUE_OK = 0,
    PL_SPSC_QUEUE_INVALID_ARGUMENT = 1,
    PL_SPSC_QUEUE_INVALID_CAPACITY = 2,
    PL_SPSC_QUEUE_OVERFLOW = 3,
    PL_SPSC_QUEUE_FULL = 4,
    PL_SPSC_QUEUE_EMPTY = 5,
    PL_SPSC_QUEUE_CORRUPT = 6
} pl_spsc_queue_status_t;

typedef struct {
    void **slots;
    size_t capacity;
    size_t mask;
    _Atomic size_t head;
    _Atomic size_t tail;
} pl_spsc_queue_t;

/*
 * Initialize a queue over caller-owned storage.
 * capacity must be a power of two, at least two, and no greater than
 * SIZE_MAX / 2. slots must reference at least capacity pointer slots.
 * Initialization is not safe while another thread accesses the queue.
 */
pl_spsc_queue_status_t pl_spsc_queue_init(
    pl_spsc_queue_t *queue,
    void **slots,
    size_t capacity
);

/* Called only by the single designated producer. NULL payloads are rejected. */
pl_spsc_queue_status_t pl_spsc_queue_try_push(
    pl_spsc_queue_t *queue,
    void *value
);

/*
 * Called only by the single designated consumer.
 * out_value is not modified when the queue is empty or invalid.
 */
pl_spsc_queue_status_t pl_spsc_queue_try_pop(
    pl_spsc_queue_t *queue,
    void **out_value
);

/* Returns zero for an invalid/uninitialized queue. */
size_t pl_spsc_queue_capacity(const pl_spsc_queue_t *queue);

/*
 * The caller must stop and join both endpoints before reinitializing or
 * destroying the queue and its slot storage.
 */

#ifdef __cplusplus
}
#endif

#endif
