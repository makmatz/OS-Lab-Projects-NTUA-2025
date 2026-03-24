# Project 2 — Thread Synchronization

This project explores POSIX thread (`pthreads`) synchronization through two case studies: a simple shared counter and a multi-threaded Mandelbrot set renderer that requires threads to output results in a strict order.

## Exercises

### [`01-sync-primitives/`](./01-sync-primitives/) — Mutex vs. Atomic Operations

Two threads (one incrementing, one decrementing) race on a shared counter N = 10,000,000 times. The final result must be zero for synchronization to be correct.

Compares two approaches:
- **Mutex** — `pthread_mutex_lock` / `pthread_mutex_unlock`
- **Atomic** — GCC built-ins `__sync_fetch_and_add` / `__sync_fetch_and_sub`

See the [exercise README](./01-sync-primitives/README.md) for details.

---

### [`02-mandelbrot-rendering/`](./02-mandelbrot-rendering/) — Ordered Mandelbrot Output

Multiple threads compute Mandelbrot set lines in parallel, but must **print them in line order** to the terminal. This requires coordination between threads that finish out of order.

Two synchronization strategies:
- **Semaphore** — threads busy-wait by repeatedly acquiring and releasing a semaphore
- **Condition variable** — threads sleep and are woken when it is their turn (more efficient)

See the [exercise README](./02-mandelbrot-rendering/README.md) for details.

## Concepts Covered

| Concept | Where |
|---------|-------|
| `pthread_create` / `pthread_join` | both exercises |
| Mutex (`pthread_mutex_t`) | sync-primitives, mandelbrot-rendering |
| GCC atomic built-ins | sync-primitives |
| POSIX semaphores (`sem_t`) | mandelbrot-rendering |
| Condition variables (`pthread_cond_t`) | mandelbrot-rendering |
| Race condition analysis | sync-primitives |
| Ordered output from unordered threads | mandelbrot-rendering |
