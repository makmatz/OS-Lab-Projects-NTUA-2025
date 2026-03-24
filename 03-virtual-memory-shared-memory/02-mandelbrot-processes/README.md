# Exercise 2 — Mandelbrot Rendering with Processes and Shared Memory

The ordered Mandelbrot rendering problem from [Project 2, Exercise 2](../../02-thread-synchronization/02-mandelbrot-rendering/), re-implemented using **`fork()`** instead of `pthread_create()`.

## The Core Challenge

Forked child processes each have their own separate address space — they cannot share a plain global variable for the "next line to print" counter. The solution: allocate the shared state in a `mmap(MAP_SHARED | MAP_ANONYMOUS)` region before forking, so all processes see the same memory.

## Shared Memory Structure

```c
typedef struct {
    sem_t sem;      // Process-shared semaphore
    int   counter;  // Next line index to print
} shared_data_t;
```

Created with:
```c
mmap(NULL, sizeof(shared_data_t), PROT_READ | PROT_WRITE,
     MAP_SHARED | MAP_ANONYMOUS, -1, 0);
```

The semaphore is initialized with `pshared = 1` so it works across process boundaries.

## Variants

| Target | Synchronization | Description |
|--------|----------------|-------------|
| `mandel-fork-sem` | Semaphore | Correct ordered output |
| `mandel-fork-nosem` | None | Demonstrates race conditions for comparison |

## Build & Run

```bash
make
./mandel-fork-sem
./mandel-fork-nosem   # observe the chaos without sync
```

Requires an **xterm** with 256-color support.

## Comparison with Project 2

| Aspect | Project 2 (threads) | This exercise (processes) |
|--------|--------------------|-----------------------------|
| Concurrency unit | `pthread_create` | `fork` |
| Shared state | Global variables | `mmap(MAP_SHARED)` |
| Semaphore scope | Thread-local (default) | Process-shared (`pshared=1`) |
| Memory isolation | Shared by default | Isolated by default |

## Source Files

| File | Role |
|------|------|
| `mandel.c` | Process management and shared memory setup |
| `mandel-lib.c/h` | Mandelbrot computation |
| `mandel-help.c/h` | xterm color output utilities |
