# Banker's Algorithm: Deadlock Avoidance in C

An implementation of the Banker's Algorithm, an operating system technique for deadlock avoidance. It checks whether the system is in a safe state and decides whether a resource request can be granted safely.


Course: Operating Systems

## Features
- Safety algorithm that finds a safe sequence of processes
- Resource-request algorithm with trial allocation and rollback
- Built-in sample data, or enter your own
- Input validation: size limits, negative values, Allocation ≤ Max, and non-numeric input
- Requests are only accepted when the starting state is safe

## Key terms
| Term | Meaning |
|---|---|
| Allocation | Resources a process currently holds |
| Max | The most a process may ever need |
| Available | Resources that are free right now |
| Need | Max − Allocation (calculated by the program) |
| Safe state | An order exists in which every process can finish, so deadlock cannot occur |

## How it works
1. **Safety check:** copy Available into Work. Find a process whose Need ≤ Work. Let it finish and add its Allocation to Work. Repeat. If every process finishes, the state is safe.
2. **Resource request:** check Request ≤ Need and Request ≤ Available. Pretend to allocate, then run the safety check. Keep the allocation if the state is safe. Otherwise roll it back and deny the request.

## Compile and run
```
gcc bankers.c -o bankers
./bankers          # Linux / Mac
.\bankers.exe      # Windows
```

## Sample run
Choose option `1` to load the built-in example (5 processes, 3 resource types):

| Process | Allocation | Max | Need |
|---|---|---|---|
| P0 | 0 1 0 | 7 5 3 | 7 4 3 |
| P1 | 2 0 0 | 3 2 2 | 1 2 2 |
| P2 | 3 0 2 | 9 0 2 | 6 0 0 |
| P3 | 2 1 1 | 2 2 2 | 0 1 1 |
| P4 | 0 0 2 | 4 3 3 | 4 3 1 |

Available: `3 3 2`

**Result:** the system is SAFE, with safe sequence `P1 -> P3 -> P4 -> P0 -> P2`.

**Requests to try:**
- P1 requests `1 0 2`: **granted**
- P0 requests `0 2 0` (after the P1 request): **denied**, because it would lead to an unsafe state

To see an unsafe state, choose option `2` and enter the same data with Available set to `0 0 0`.

## Files
- `bankers.c`: the C program
