#define _POSIX_C_SOURCE 200809L

#include <pytyliki/bounded_spsc_queue.h>

#include <assert.h>
#include <pthread.h>
#include <stdatomic.h>
#include <sched.h>
#include <stddef.h>
#include <stdint.h>

#define ITEM_COUNT 100000u
#define QUEUE_CAPACITY 256u

typedef struct {
    pl_spsc_queue_t *queue;
    int *items;
    _Atomic int failed;
} stress_context_t;

static void *producer_main(void *opaque)
{
    stress_context_t *context = (stress_context_t *)opaque;

    for (size_t index = 0u; index < ITEM_COUNT; ++index) {
        pl_spsc_queue_status_t status;
        if (atomic_load_explicit(&context->failed, memory_order_acquire)) {
            return NULL;
        }
        do {
            if (atomic_load_explicit(&context->failed, memory_order_acquire)) {
                return NULL;
            }
            status = pl_spsc_queue_try_push(
                context->queue,
                &context->items[index]);
            if (status == PL_SPSC_QUEUE_FULL) {
                (void)sched_yield();
            }
        } while (status == PL_SPSC_QUEUE_FULL);

        if (status != PL_SPSC_QUEUE_OK) {
            atomic_store_explicit(&context->failed, 1, memory_order_release);
            return NULL;
        }
    }
    return NULL;
}

static void *consumer_main(void *opaque)
{
    stress_context_t *context = (stress_context_t *)opaque;

    for (size_t expected = 0u; expected < ITEM_COUNT; ++expected) {
        void *value = NULL;
        if (atomic_load_explicit(&context->failed, memory_order_acquire)) {
            return NULL;
        }
        pl_spsc_queue_status_t status;

        do {
            if (atomic_load_explicit(&context->failed, memory_order_acquire)) {
                return NULL;
            }
            status = pl_spsc_queue_try_pop(context->queue, &value);
            if (status == PL_SPSC_QUEUE_EMPTY) {
                (void)sched_yield();
            }
        } while (status == PL_SPSC_QUEUE_EMPTY);

        if (status != PL_SPSC_QUEUE_OK ||
            value != &context->items[expected] ||
            *(const int *)value != (int)expected) {
            context->failed = 1;
            return NULL;
        }
    }
    return NULL;
}

int main(void)
{
    static int items[ITEM_COUNT];
    void *slots[QUEUE_CAPACITY];
    pl_spsc_queue_t queue;
    stress_context_t context;
    pthread_t producer;
    pthread_t consumer;

    for (size_t index = 0u; index < ITEM_COUNT; ++index) {
        items[index] = (int)index;
    }

    assert(pl_spsc_queue_init(&queue, slots, QUEUE_CAPACITY) ==
           PL_SPSC_QUEUE_OK);
    context.queue = &queue;
    context.items = items;
    atomic_init(&context.failed, 0);

    assert(pthread_create(&producer, NULL, producer_main, &context) == 0);
    assert(pthread_create(&consumer, NULL, consumer_main, &context) == 0);
    assert(pthread_join(producer, NULL) == 0);
    assert(pthread_join(consumer, NULL) == 0);
    assert(atomic_load_explicit(&context.failed, memory_order_acquire) == 0);

    return 0;
}
