# Exercise 4 — Dynamic Worker Pool

A three-process distributed architecture for parallel character counting, where the number of worker processes can be adjusted interactively at runtime.

## Architecture

```
┌─────────────┐   pipe   ┌──────────────┐   pipe   ┌──────────────┐
│   FrontEnd  │ ◄──────► │  Dispatcher  │ ◄──────► │  Worker × N  │
│  (UI layer) │          │ (coordinator) │          │ (computation) │
└─────────────┘          └──────────────┘          └──────────────┘
```

### FrontEnd (`src/frontend.c`)
- Interactive terminal interface
- Accepts user commands: `a` (add worker), `r` (remove worker), `w` (show process tree), `p` (show progress), `q` (quit)
- Communicates with the Dispatcher via non-blocking pipe reads

### Dispatcher (`src/dispatcher.c`)
- Divides the input file into 2048-byte chunks
- Distributes chunks to available workers
- Dynamically spawns or terminates workers on demand (up to 128)
- Aggregates results and tracks overall progress

### Worker (`src/worker.c`)
- Spawned by the Dispatcher at runtime
- Reads its assigned chunk with `pread()`
- Counts occurrences of the target character
- Returns the count to the Dispatcher via a pipe

## Build

```bash
make
```

Produces the `er4` executable.

**Generate a 1 GB test file** (optional):
```bash
bash genrnd.sh
```

## Usage

```bash
./er4 <input_file> <output_file> <character>
```

Once running, use the interactive prompt:

| Key | Action |
|-----|--------|
| `a` | Add a new worker |
| `r` | Remove a worker |
| `w` | Print the process tree (`pstree`) |
| `p` | Show completion percentage |
| `q` | Quit |

## Key Implementation Details

- **Chunk size:** `CHUNK_SIZE = 2048` bytes
- **Max workers:** `MAX_WORKERS = 128`
- **Communication:** anonymous pipes between each process pair
- **Non-blocking reads:** `fcntl(fd, F_SETFL, O_NONBLOCK)` on the FrontEnd side
- **State machine:** command codes (`CODE_OK`, `CODE_FINISHED`, `CODE_WAITING`, etc.) passed through pipes

## Source Files

```
src/
├── main.c        # Entry point: creates pipes, forks FrontEnd and Dispatcher
├── common.h/c    # Shared constants, command codes, helper utilities
├── frontend.h/c  # User interface and command handling
├── dispatcher.h/c# Worker pool management and result aggregation
└── worker.h/c    # Character counting worker logic
```
