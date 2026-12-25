#include <pytyliki/bounded_spsc_queue.h>

#include <assert.h>
#include <stdint.h>
#include <stddef.h>

int main(void)
{
    pl_spsc_queue_t queue;
    void *slots[4];
    int items[6] = { 10, 20, 30, 40, 50, 60 };
    void *value = NULL;

    assert(pl_spsc_queue_init(&queue, slots, 4u) == PL_SPSC_QUEUE_OK);
    assert(pl_spsc_queue_capacity(&queue) == 4u);

    value = &items[5];
    assert(pl_spsc_queue_try_pop(&queue, &value) == PL_SPSC_QUEUE_EMPTY);
    assert(value == &items[5]);

    assert(pl_spsc_queue_try_push(&queue, &items[0]) == PL_SPSC_QUEUE_OK);
    assert(pl_spsc_queue_try_push(&queue, &items[1]) == PL_SPSC_QUEUE_OK);
    assert(pl_spsc_queue_try_push(&queue, &items[2]) == PL_SPSC_QUEUE_OK);
    assert(pl_spsc_queue_try_push(&queue, &items[3]) == PL_SPSC_QUEUE_OK);
    assert(pl_spsc_queue_try_push(&queue, &items[4]) == PL_SPSC_QUEUE_FULL);

    assert(pl_spsc_queue_try_pop(&queue, &value) == PL_SPSC_QUEUE_OK);
    assert(value == &items[0]);
    assert(pl_spsc_queue_try_pop(&queue, &value) == PL_SPSC_QUEUE_OK);
    assert(value == &items[1]);

    /* Wrapped ring indices retain FIFO order and bounded capacity. */
    assert(pl_spsc_queue_try_push(&queue, &items[4]) == PL_SPSC_QUEUE_OK);
    assert(pl_spsc_queue_try_push(&queue, &items[5]) == PL_SPSC_QUEUE_OK);
    assert(pl_spsc_queue_try_push(&queue, &items[0]) == PL_SPSC_QUEUE_FULL);

    assert(pl_spsc_queue_try_pop(&queue, &value) == PL_SPSC_QUEUE_OK);
    assert(value == &items[2]);
    assert(pl_spsc_queue_try_pop(&queue, &value) == PL_SPSC_QUEUE_OK);
    assert(value == &items[3]);
    assert(pl_spsc_queue_try_pop(&queue, &value) == PL_SPSC_QUEUE_OK);
    assert(value == &items[4]);
    assert(pl_spsc_queue_try_pop(&queue, &value) == PL_SPSC_QUEUE_OK);
    assert(value == &items[5]);
    assert(pl_spsc_queue_try_pop(&queue, &value) == PL_SPSC_QUEUE_EMPTY);

    assert(pl_spsc_queue_try_push(&queue, NULL) == PL_SPSC_QUEUE_INVALID_ARGUMENT);
    assert(pl_spsc_queue_try_push(NULL, &items[0]) == PL_SPSC_QUEUE_INVALID_ARGUMENT);
    assert(pl_spsc_queue_try_pop(&queue, NULL) == PL_SPSC_QUEUE_INVALID_ARGUMENT);
    assert(pl_spsc_queue_try_pop(NULL, &value) == PL_SPSC_QUEUE_INVALID_ARGUMENT);
    assert(pl_spsc_queue_capacity(NULL) == 0u);

    assert(pl_spsc_queue_init(&queue, NULL, 4u) == PL_SPSC_QUEUE_INVALID_ARGUMENT);
    assert(pl_spsc_queue_init(&queue, slots, 0u) == PL_SPSC_QUEUE_INVALID_CAPACITY);
    assert(pl_spsc_queue_init(&queue, slots, 1u) == PL_SPSC_QUEUE_INVALID_CAPACITY);
    assert(pl_spsc_queue_init(&queue, slots, 3u) == PL_SPSC_QUEUE_INVALID_CAPACITY);
    assert(pl_spsc_queue_init(&queue, slots, SIZE_MAX / 2u + 1u) ==
           PL_SPSC_QUEUE_OVERFLOW);

    return 0;
}
