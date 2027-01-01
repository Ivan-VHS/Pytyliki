#include <pytyliki/bounded_spsc_queue.h>

#include <stdint.h>
#include <stdatomic.h>

static int is_power_of_two(size_t value)
{
    return value != 0u && (value & (value - 1u)) == 0u;
}

static int queue_metadata_valid(const pl_spsc_queue_t *queue)
{
    return queue != NULL &&
           queue->slots != NULL &&
           queue->capacity >= 2u &&
           queue->capacity <= SIZE_MAX / 2u &&
           is_power_of_two(queue->capacity) &&
           queue->mask == queue->capacity - 1u;
}

pl_spsc_queue_status_t pl_spsc_queue_init(
    pl_spsc_queue_t *queue,
    void **slots,
    size_t capacity)
{
    size_t storage_bytes;

    if (queue == NULL || slots == NULL) {
        return PL_SPSC_QUEUE_INVALID_ARGUMENT;
    }
    if (capacity < 2u || !is_power_of_two(capacity)) {
        return PL_SPSC_QUEUE_INVALID_CAPACITY;
    }
    if (capacity > SIZE_MAX / 2u ||
        capacity > SIZE_MAX / sizeof(*slots)) {
        return PL_SPSC_QUEUE_OVERFLOW;
    }

    storage_bytes = capacity * sizeof(*slots);
    if ((uintmax_t)storage_bytes >
        (uintmax_t)(UINTPTR_MAX - (uintptr_t)slots)) {
        return PL_SPSC_QUEUE_OVERFLOW;
    }
    if (((uintptr_t)slots % (uintptr_t)_Alignof(void *)) != 0u) {
        return PL_SPSC_QUEUE_INVALID_ARGUMENT;
    }

    for (size_t index = 0u; index < capacity; ++index) {
        slots[index] = NULL;
    }

    queue->slots = slots;
    queue->capacity = capacity;
    queue->mask = capacity - 1u;
    atomic_init(&queue->head, 0u);
    atomic_init(&queue->tail, 0u);
    return PL_SPSC_QUEUE_OK;
}

pl_spsc_queue_status_t pl_spsc_queue_try_push(
    pl_spsc_queue_t *queue,
    void *value)
{
    size_t tail;
    size_t head;

    if (!queue_metadata_valid(queue) || value == NULL) {
        return PL_SPSC_QUEUE_INVALID_ARGUMENT;
    }

    tail = atomic_load_explicit(&queue->tail, memory_order_relaxed);
    head = atomic_load_explicit(&queue->head, memory_order_acquire);

    /* Unsigned subtraction intentionally remains valid across counter wrap. */
    if ((size_t)(tail - head) >= queue->capacity) {
        return PL_SPSC_QUEUE_FULL;
    }

    queue->slots[tail & queue->mask] = value;
    atomic_store_explicit(&queue->tail, tail + 1u, memory_order_release);
    return PL_SPSC_QUEUE_OK;
}

pl_spsc_queue_status_t pl_spsc_queue_try_pop(
    pl_spsc_queue_t *queue,
    void **out_value)
{
    size_t head;
    size_t tail;
    void *value;

    if (!queue_metadata_valid(queue) || out_value == NULL) {
        return PL_SPSC_QUEUE_INVALID_ARGUMENT;
    }

    head = atomic_load_explicit(&queue->head, memory_order_relaxed);
    tail = atomic_load_explicit(&queue->tail, memory_order_acquire);
    if (head == tail) {
        return PL_SPSC_QUEUE_EMPTY;
    }
    if ((size_t)(tail - head) > queue->capacity) {
        return PL_SPSC_QUEUE_CORRUPT;
    }

    value = queue->slots[head & queue->mask];
    if (value == NULL) {
        return PL_SPSC_QUEUE_CORRUPT;
    }

    queue->slots[head & queue->mask] = NULL;
    atomic_store_explicit(&queue->head, head + 1u, memory_order_release);
    *out_value = value;
    return PL_SPSC_QUEUE_OK;
}

size_t pl_spsc_queue_capacity(const pl_spsc_queue_t *queue)
{
    return queue_metadata_valid(queue) ? queue->capacity : 0u;
}
