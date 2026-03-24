# Exercise 2 — Multi-threaded Mandelbrot Rendering with Ordered Output

Renders the Mandelbrot set using multiple POSIX threads, each computing a subset of lines. The challenge: threads finish in arbitrary order but **must print lines sequentially** to produce correct output.

## The Ordering Problem

Each thread is assigned lines in a round-robin fashion (e.g., with 4 threads: thread 0 → lines 0, 4, 8, …; thread 1 → lines 1, 5, 9, …). A thread that finishes its computation early must wait until all previous lines have been printed before it can output its own.

## Synchronization Strategies

### Semaphore version (`mandel-sem`)
- A shared semaphore controls access to the print section
- Threads busy-wait: acquire → check if their turn → release and retry if not
- Simple but wastes CPU cycles while waiting

### Condition variable version (`mandel-cond`)
- A `pthread_cond_t` + `pthread_mutex_t` pair replaces the semaphore
- Threads sleep (`pthread_cond_wait`) until signaled that it is their turn
- The thread that just printed broadcasts to wake all waiting threads
- More CPU-efficient than the semaphore approach

## Build

```bash
make
```

Produces:

| Target | Description |
|--------|-------------|
| `mandel-sem` | Semaphore-synchronized version |
| `mandel-cond` | Condition variable version |

## Run

```bash
./mandel-sem
./mandel-cond
```

Requires an **xterm** with 256-color support — the Mandelbrot set is rendered with colored characters directly in the terminal.

## Output

- Grid size: **50 rows × 90 columns** per thread segment
- Colors map to iteration counts at each point in the complex plane

## Source Files

| File | Role |
|------|------|
| `mandel.c` | Thread creation, synchronization logic |
| `mandel-lib.c/h` | Core Mandelbrot computation (`mandel_iterations_at_point`) |
| `mandel-help.c/h` | xterm color output (`compute_mandel_line`, `output_mandel_line`) |
