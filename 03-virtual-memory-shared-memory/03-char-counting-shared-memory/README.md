# Exercise 3 — Parallel Character Counting with Shared Memory

An evolution of the pipe-based parallel counter from [Project 1, Exercise 3](../../01-process-management-ipc/). Instead of routing results through a pipe, **21 child processes atomically update a shared memory counter** using a POSIX semaphore.

## Approach

```
┌──────────────────────────────────────┐
│       mmap(MAP_SHARED|MAP_ANONYMOUS) │
│  ┌──────────┬──────────────────────┐ │
│  │  sem_t   │  int counter         │ │
│  └──────────┴──────────────────────┘ │
└──────────────────────────────────────┘
         ▲  semaphore-protected writes
         │
  ┌──────┴──────────────────────────────┐
  │  Child 0  │  Child 1  │ … │ Child 20│
  └─────────────────────────────────────┘
  Each reads its file chunk with pread()
  and increments the shared counter once
```

## Shared Memory Structure

```c
typedef struct {
    sem_t sem;    // Process-shared semaphore (pshared = 1)
    int counter;  // Accumulated character count
} shared_data_t;
```

### Critical Section (per child)

```c
// Count independently — no sync needed here
int count = count_chars(file, chunk_offset, chunk_size, target_char);

// Atomically add to shared result
sem_wait(&shared->sem);
shared->counter += count;
sem_post(&shared->sem);
```

The semaphore protects only the short accumulation step, maximizing parallel work.

## Comparison with Project 1, Exercise 3

| Aspect | Project 1 (pipe) | This exercise (shared memory) |
|--------|-----------------|-------------------------------|
| IPC mechanism | Anonymous pipe | `mmap(MAP_SHARED)` |
| Synchronization | `write` is atomic for small sizes | POSIX semaphore |
| Aggregation | Parent reads N values and sums | Children write directly to counter |
| Complexity | Higher (pipe management) | Lower (single shared variable) |

## Build & Run

```bash
make
./er3 <input_file> <output_file> <character>
```

## Key Details

- **21 child processes** (P = 21), each handles `file_size / 21` bytes
- File is accessed with `pread()` — no seeking, safe for concurrent use
- One shared memory page (`mmap` of `sizeof(shared_data_t)`)
- Parent waits for all children with `waitpid` before writing the result
