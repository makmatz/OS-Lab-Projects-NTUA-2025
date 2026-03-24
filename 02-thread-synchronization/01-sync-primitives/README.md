# Exercise 1 — Mutex vs. Atomic Counter

A benchmark-style experiment comparing two synchronization methods for protecting a shared integer counter accessed by two concurrent threads.

## Problem

Two POSIX threads share a single `long long` variable initialized to `0`:
- **Thread A** increments it N = 10,000,000 times
- **Thread B** decrements it N = 10,000,000 times

Without synchronization, a data race causes the final value to be non-zero. The goal is to ensure the result is always exactly `0`.

## Synchronization Methods

### Mutex (`simplesync-mutex`)
```c
pthread_mutex_lock(&mutex);
shared_var++;
pthread_mutex_unlock(&mutex);
```
Serializes access to the critical section using a kernel-managed lock.

### Atomic Operations (`simplesync-atomic`)
```c
__sync_fetch_and_add(&shared_var, 1);  // increment
__sync_fetch_and_sub(&shared_var, 1);  // decrement
```
Uses CPU-level atomic instructions — lock-free, no kernel involvement.

## Build

```bash
make
```

Produces four targets:

| Target | Description |
|--------|-------------|
| `simplesync-mutex` | Mutex-synchronized binary |
| `simplesync-atomic` | Atomic-synchronized binary |
| `simplesync-mutex.s` | Assembly output for mutex version |
| `simplesync-atomic.s` | Assembly output for atomic version |

## Run

```bash
./simplesync-mutex
./simplesync-atomic
```

Both should print `Result: 0` if synchronization is correct.
