# OS Lab Projects — NTUA 2025

Operating Systems lab assignments from the **National Technical University of Athens (NTUA)**, ECE Department, 2025.

Each project explores a core OS concept through progressively complex C programs, building from basic system calls up to multi-process/multi-thread architectures with advanced synchronization.

## Repository Structure

```
.
├── 01-process-management-ipc/       # Process creation, IPC via pipes and signals
├── 02-thread-synchronization/       # POSIX threads, mutexes, semaphores, condition variables
└── 03-virtual-memory-shared-memory/ # Virtual memory, mmap, inter-process shared memory
```

## Projects Overview

### [01 — Process Management & IPC](./01-process-management-ipc/)

Covers the full lifecycle of UNIX processes: creation with `fork()`, execution with `execv()`, inter-process communication via **pipes** and **signals**, and parallel file processing with a dynamic worker pool.

| Exercise | Description |
|----------|-------------|
| `01-char-counting.c` | Single-process character counting using low-level file I/O |
| `02-fork-basics.c` | Process creation with `fork()` and basic IPC |
| `03-parallel-pipe.c` | Parallel character counting across 21 processes via a pipe |
| [`04-dynamic-worker-pool/`](./01-process-management-ipc/04-dynamic-worker-pool/) | 3-process architecture (FrontEnd + Dispatcher + Workers) with dynamic worker management |

### [02 — Thread Synchronization](./02-thread-synchronization/)

Explores POSIX thread synchronization primitives with two case studies: a simple shared counter and a multi-threaded Mandelbrot set renderer that requires ordered output.

| Exercise | Description |
|----------|-------------|
| [`01-sync-primitives/`](./02-thread-synchronization/01-sync-primitives/) | Mutex vs. GCC atomic operations for a shared counter |
| [`02-mandelbrot-rendering/`](./02-thread-synchronization/02-mandelbrot-rendering/) | Ordered Mandelbrot output using semaphores vs. condition variables |

### [03 — Virtual Memory & Shared Memory](./03-virtual-memory-shared-memory/)

Dives into virtual memory mechanics, `mmap`, copy-on-write, and inter-process synchronization through memory-mapped shared regions and POSIX semaphores.

| Exercise | Description |
|----------|-------------|
| [`01-memory-mapping-analysis/`](./03-virtual-memory-shared-memory/01-memory-mapping-analysis/) | Inspect CoW, physical addresses, and page permissions via `/proc` |
| [`02-mandelbrot-processes/`](./03-virtual-memory-shared-memory/02-mandelbrot-processes/) | Mandelbrot with `fork()` + shared memory semaphore instead of threads |
| [`03-char-counting-shared-memory/`](./03-virtual-memory-shared-memory/03-char-counting-shared-memory/) | Parallel character counting with `mmap` shared memory instead of pipes |

## Key Technologies

- **Process API:** `fork`, `execv`, `wait`, `waitpid`, `kill`, `SIGSTOP`, `SIGINT`
- **IPC:** anonymous pipes, POSIX semaphores, `mmap(MAP_SHARED | MAP_ANONYMOUS)`
- **Threading:** POSIX threads (`pthread_create`, `pthread_join`), mutexes, condition variables
- **Memory:** `mmap`, `mprotect`, `munmap`, `pread`, `/proc/[pid]/maps`, `/proc/[pid]/pagemap`
- **Atomics:** GCC built-ins (`__sync_fetch_and_add`, `__sync_fetch_and_sub`)
- **Build:** GCC + GNU Make

## Building

Each exercise has its own `Makefile`. Navigate to the exercise directory and run:

```bash
make
```

## Requirements

- GCC (with pthreads support)
- Linux (required for `/proc` filesystem in Project 3)
- xterm with 256-color support (for Mandelbrot visualizations in Projects 2 & 3)
