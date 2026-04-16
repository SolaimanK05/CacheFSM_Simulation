# Cache Controller FSM Simulator

A cycle-accurate simulation of an FSM-based cache controller, written in C++.

---

## Introduction

A cache controller is a specialized hardware component which is often built into the CPU that acts as an intermediary between the CPU and the main memory (DRAM). It automatically stores, retrieves and updates frequently used data to reduce latency. It acts as the brain for the cache and decides when to move data from main memory to cache and also update incoming data to the main memory. It improves overall system performance.

In this project we focused on the implementation of the simulation of a Finite State Machine (FSM) based simple cache controller. The FSM transitions through four distinct states, the IDLE state, the COMPARE_TAG state, the WRITE_BACK state and finally the ALLOCATE state. It also has a write-back policy that ensures that the main memory is updated only when a dirty cache block is being removed, thus optimizing the bus traffic.

The simulation demonstrates how a cache controller reacts to CPU requests and seamlessly transitions between different states. The code for the implementation is explained in the following sections with more detail.


---

## Features

- **Four FSM States** — `IDLE`, `COMPARE_TAG`, `WRITE_BACK`, and `ALLOCATE`, each with accurate transition logic.
- **Write-Back Policy** — The dirty bit is tracked per block. Main memory only gets updated when a modified block is evicted, not on every write.
- **DRAM Latency Simulation** — Configurable wait-states replicate the timing penalty of a real DRAM access.
- **Cycle-by-Cycle Trace** — Every clock cycle outputs the active control signals (`Ready`, `Busy`, `Valid`, `Dirty`) and the current FSM state, making it straightforward to debug or analyze behavior.

---

## Getting Started

### Prerequisites

You need a C++ compiler with C++17 support (or later). That's it.

| Platform | Recommended Compiler |
|---|---|
| Windows | MinGW-w64, MSVC, or Clang |
| Linux | GCC or Clang |
| macOS | Clang (via Xcode CLI tools) or GCC |

### Building

From the project root, run:

```bash
g++ -o cache_sim main.cpp
```

### Running

**Windows (Command Prompt)**
```
cache_sim
```

**Windows (PowerShell)**
```powershell
./cache_sim
```

**Linux / macOS**
```bash
chmod +x cache_sim   # only needed if you get a permission error
./cache_sim
```

---

## Using the Simulator

Once the simulator is running, you feed commands into the CPU queue one at a time:

| Command | What It Does |
|---|---|
| `READ <addr>` | Issues a read request to the given memory address |
| `WRITE <addr> <val>` | Writes a value to an address and sets the dirty bit |
| `EXIT` | Shuts down the simulation |

### Recommended Test Sequence

This sequence is designed to walk through every major cache event in order:

1. **`READ 10`** — The cache is empty, so this triggers a *cold miss*. Watch the FSM move through `COMPARE_TAG` → `ALLOCATE` as it fetches the block from memory.

2. **`WRITE 10 99`** — The block is already cached, so this is a *hit*. The value updates in-cache and the dirty bit flips to `1`. No memory access occurs.

3. **`READ 20`** — A different address is requested, but the current block is dirty. The FSM has to write it back to memory first (`WRITE_BACK`), then fetch the new block (`ALLOCATE`). This is the full dirty-miss path.

Running these three commands exercises every state in the FSM at least once.

---

## Project Structure

```
.
├── main.cpp      # FSM logic, cache controller class, and simulation loop
└── README.md     # This file
```

---

## Contributors

| Name | Student ID |
|---|---|
| S. M. Solaiamn Kalam | 230041254 |
| Samman Rahin | 230041260 |
| Mahmudul Hassan | 230041230 |
