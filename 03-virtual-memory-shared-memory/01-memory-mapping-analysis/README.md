# Exercise 1 — Virtual Memory Exploration

An interactive investigation of how the Linux virtual memory subsystem behaves across a `fork()`, with particular focus on **copy-on-write (CoW)**, physical address sharing, and page protection.

## What It Does

The program creates a parent and a child process, then walks through a sequence of steps — stopping after each one with `SIGSTOP` — so you can observe memory state at each stage using `/proc`.

Three types of memory regions are mapped and analyzed:

| Region | Type | CoW on fork? |
|--------|------|--------------|
| Private heap buffer (`malloc`-style) | Private anonymous | Yes |
| Shared heap buffer | `MAP_SHARED \| MAP_ANONYMOUS` | No (truly shared) |
| File-backed buffer | `MAP_SHARED` file mapping | No |

## How to Use

```bash
make
./mmap <file_path>
```

The program stops at each step. While it is stopped, you can inspect the process state manually:

```bash
# View virtual memory layout
cat /proc/<pid>/maps

# Read physical address of a virtual address (requires root or CONFIG_PROC_PAGE_MONITOR)
cat /proc/<pid>/pagemap
```

Press `SIGCONT` (or `fg` if running in shell) to advance to the next step.

## Steps Demonstrated

1. Parent creates private and shared buffers
2. `fork()` — child gets a copy of the page table
3. Inspect that parent and child share the same **physical** pages (CoW not yet triggered)
4. Child writes to private buffer — CoW triggers, physical pages diverge
5. Child writes to shared buffer — both processes see the change
6. `mprotect()` changes page permissions; verify via `/proc/[pid]/maps`
7. Final cleanup with `munmap()`

## Helper Functions

| Function | Purpose |
|----------|---------|
| `show_maps(pid)` | Prints `/proc/[pid]/maps` |
| `get_physical_address(pid, va)` | Reads physical frame number from `/proc/[pid]/pagemap` |
| `show_va_info(pid, va)` | Prints virtual address metadata |

## Source Files

```
mmap.c       # Main program with step-by-step memory analysis
help.c/h     # Helper utilities for /proc inspection
file.txt     # Sample file used for the file-backed mmap region
```
