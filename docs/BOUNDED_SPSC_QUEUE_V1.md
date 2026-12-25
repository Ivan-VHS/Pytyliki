# Bounded SPSC queue v1

**Module:** pytyliki_spsc_queue  
**Language:** C11  
**Contract:** one producer, one consumer, caller-owned pointer slots.

## Behavior

- Fixed power-of-two capacity, minimum two slots.
- FIFO ordering with monotonically advancing unsigned sequence counters.
- Single producer publishes each slot with a release store; single consumer observes it with an acquire load.
- Consumer releases the slot with a release store; producer observes released capacity with an acquire load.
- Full queues return PL_SPSC_QUEUE_FULL; no existing item is overwritten or discarded.
- Empty queues return PL_SPSC_QUEUE_EMPTY.
- The queue does not allocate, free, block, schedule workers, or retain ownership of payloads.
- Payload pointers must be non-null. The caller owns the pointed-to objects and must keep them alive while queued.

## Concurrency boundary

Exactly one thread may call pl_spsc_queue_try_push and exactly one thread may call pl_spsc_queue_try_pop. The API is not MPSC, SPMC, or MPMC. Initialization, reinitialization, and destruction require both endpoints to be quiescent.

C11 atomics provide the ordering contract; the module does not promise that a target implements every atomic operation as a hardware lock-free instruction. No scheduler, worker pool, barrier, timeout, cancellation, or stream-graph executor is included.

## Validation

CTest covers initialization limits, invalid arguments, FIFO ordering, full/empty backpressure, ring wraparound, null payload rejection, and output preservation on empty reads. On Unix, a pthread stress test concurrently transfers 100,000 ordered payloads through a 256-slot queue. Hardware lock-free guarantees and target-specific multicore qualification remain separate requirements.
