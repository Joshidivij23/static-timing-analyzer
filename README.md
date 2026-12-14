# Static Timing Analyzer: shortest and critical paths through ISCAS'85 netlists

A small C++17 command-line tool that reads a combinational circuit in ISCAS'85 `.bench` format, turns it into a
weighted graph, and reports either the **critical (longest-delay) path** or the **shortest-delay path** between a
primary input and a primary output.

**1** source file · **0** dependencies beyond the C++ standard library · **12** automated tests · **2** analysis modes

**Status: working teaching tool, not a sign-off STA.** Delay is a simple fan-out model (see
[Delay model](#delay-model)), not a cell library with real gate delays, slews or wire loads.

## How it works

```mermaid
flowchart LR
  BENCH[".bench netlist"] --> PARSE["Parse INPUT / OUTPUT<br/>and gate lines"]
  PARSE --> GRAPH["Directed graph<br/>edge weight = fan-out"]
  GRAPH --> CRIT["--critical:<br/>longest path,<br/>topological order"]
  GRAPH --> MIN["default:<br/>shortest path,<br/>Dijkstra"]
  CRIT --> OUT["Delay + path"]
  MIN --> OUT
```

1. **Parse.** Each signal is a node. Each gate input becomes an edge from the input signal to the gate's output signal.
2. **Weight.** Every edge leaving a signal gets that signal's fan-out count as its delay. A signal that drives more gates
   counts as slower.
3. **Analyse.**
   - `--critical` finds the **longest** path from the input to the output. This is what static timing analysis cares
     about: the slowest path sets the circuit's maximum speed. Because a combinational netlist is a DAG, this is done
     with a topological sort (Kahn's algorithm) and a longest-path pass, in linear time. A netlist with a
     combinational loop is rejected.
   - Without the flag, the tool runs Dijkstra's algorithm and reports the **shortest** path. That is the original
     behaviour of this project, kept so the two can be compared.

## Build and test

```bash
make        # builds ./iscas  (g++ -std=c++17)
make test   # runs tests/run_tests.sh against c17.bench
```

The expected answers in the tests were worked out by hand from `c17.bench`.

## Usage

```bash
./iscas <netlist.bench> <start_input> <end_output> [--critical]
```

Using the included [`c17.bench`](c17.bench), the smallest ISCAS'85 benchmark (6 NAND gates):

```console
$ ./iscas c17.bench 3 23 --critical
Critical (maximum) delay from 3 to 23 is: 6
Path: 3 -> 11 -> 16 -> 23

$ ./iscas c17.bench 3 23
Minimum delay from 3 to 23 is: 5
Path: 3 -> 11 -> 19 -> 23
```

Hand check for the critical path: signal `3` drives 2 gates (`10`, `11`), `11` drives 2 (`16`, `19`) and `16` drives 2
(`22`, `23`), so 2 + 2 + 2 = 6. The shortest route goes through `19` instead, which drives only 1 gate: 2 + 2 + 1 = 5.

## Delay model

Edge weight = fan-out of the driving signal. That is a rough stand-in for load-dependent delay and makes results easy to
check by hand. It ignores gate type, the number of gate inputs, rise/fall differences, wire delay and required times, so
there is no slack calculation. Larger ISCAS'85 circuits (`c432`, `c880`, ...) use the same format and should parse, but
only `c17` is tested here.

## Input format

- `INPUT(signal)` declares a primary input
- `OUTPUT(signal)` declares a primary output
- `out = GATE(in1, in2, ...)` declares a gate and its inputs (gate type is read but not used for delay)
- Lines starting with `#` are comments

## Error handling

Each of these prints a specific message and exits with a non-zero code:

- Wrong number of arguments (prints usage)
- Netlist file not found
- Start signal is not an `INPUT`, or end signal is not an `OUTPUT`
- No path from start to end
- Combinational loop (in `--critical` mode)

## Background

Written as a personal/coursework project to explore graph algorithms applied to digital circuit timing.

The original parser and Dijkstra search are my own code. The `--critical` mode, tests, `c17.bench` and this README were
added in 2026 with help from an AI assistant (Claude).

## License

[MIT](LICENSE)
