# Project 3 — Virtual Memory & Shared Memory

This project investigates virtual memory internals and inter-process shared memory, moving from low-level memory inspection to practical synchronization across processes using `mmap`.

## Exercises

### [`01-memory-mapping-analysis/`](./01-memory-mapping-analysis/) — Virtual Memory Exploration

A step-by-step dissection of how virtual and physical memory relate after `fork()`. Inspects copy-on-write (CoW) behavior, physical address sharing, and page permission changes via the Linux `/proc` filesystem.

Key system calls: `fork`, `mmap`, `mprotect`, `munmap`, `SIGSTOP`

---

### [`02-mandelbrot-processes/`](./02-mandelbrot-processes/) — Mandelbrot with Processes and Shared Memory

The same ordered-output Mandelbrot problem from Project 2, but re-implemented using **`fork()`** instead of `pthread_create()`. Because child processes do not share memory automatically, the synchronization counter and semaphore are placed in an `mmap(MAP_SHARED | MAP_ANONYMOUS)` region accessible by all processes.

---

### [`03-char-counting-shared-memory/`](./03-char-counting-shared-memory/) — Character Counting via Shared Memory

An evolution of the pipe-based exercise from Project 1. Instead of writing results into a pipe, 21 child processes atomically update a **shared memory counter** protected by a POSIX semaphore initialized with `pshared=1`.

## Concepts Covered

| Concept | Where |
|---------|-------|
| `mmap` / `munmap` | all exercises |
| `MAP_SHARED | MAP_ANONYMOUS` | all exercises |
| Copy-on-write (CoW) after `fork` | memory-mapping-analysis |
| Physical address inspection (`/proc/pagemap`) | memory-mapping-analysis |
| `mprotect` — page permission changes | memory-mapping-analysis |
| Cross-process semaphores (`sem_init` with `pshared=1`) | mandelbrot-processes, char-counting-shared-memory |
| `fork` for parallelism (vs. threads) | mandelbrot-processes, char-counting-shared-memory |
| `pread` for parallel file access | char-counting-shared-memory |
