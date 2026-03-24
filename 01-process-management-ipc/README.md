# Project 1 — Process Management & IPC

This project covers the fundamentals of UNIX process management and inter-process communication (IPC), progressing from single-process file I/O through to a full multi-process worker pool architecture.

## Exercises

### `01-char-counting.c` — Character Counting (Single Process)

A baseline implementation that reads an input file and counts occurrences of a specified character using low-level POSIX file I/O (`open`, `read`, `write`, `close`).

**Usage:**
```bash
gcc 01-char-counting.c -o char-counting
./char-counting <input_file> <output_file> <character>
```

---

### `02-fork-basics.c` — Process Creation with `fork()`

Introduces `fork()` by spawning a child process that performs the character counting task. Demonstrates:
- How parent and child get separate copies of variables after `fork()`
- Parent waiting for child with `wait()`
- Launching another program from a child with `execv()`

**Usage:**
```bash
gcc 02-fork-basics.c -o fork-basics
./fork-basics <input_file> <output_file> <character>
```

---

### `03-parallel-pipe.c` — Parallel Character Counting via Pipe

Spawns **21 child processes** that divide the input file into equal chunks and count characters in parallel. Results are aggregated in the parent through an anonymous **pipe**.

Key concepts:
- `pread()` for positional reads without seeking
- Pipe as a simple many-to-one communication channel
- `SIGINT` handler that reports the running process count

**Usage:**
```bash
gcc 03-parallel-pipe.c -o parallel-pipe
./parallel-pipe <input_file> <output_file> <character>
```

---

### [`04-dynamic-worker-pool/`](./04-dynamic-worker-pool/) — Dynamic Worker Pool Architecture

The most complex exercise: a **3-process distributed system** where workers are created and destroyed at runtime based on user commands.

See its [dedicated README](./04-dynamic-worker-pool/README.md) for full details.

## Concepts Covered

| Concept | Where |
|---------|-------|
| Low-level file I/O (`open`/`read`/`write`) | er1, er2, er3 |
| Process creation (`fork`) | er2, er3, er4 |
| Program replacement (`execv`) | er2 |
| Parallel processing with child processes | er3, er4 |
| Anonymous pipes | er3, er4 |
| Signal handling (`SIGINT`, `SIGSTOP`) | er3, er4 |
| Dynamic worker management | er4 |
| Non-blocking I/O (`O_NONBLOCK`) | er4 |
