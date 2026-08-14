# Static Timing Analyzer for ISCAS'85 Circuits

A C++ command-line tool that computes minimum input-to-output propagation delay through a combinational logic circuit, using a fan-out-weighted graph model and Dijkstra's algorithm.

## What this does

Given a circuit netlist in ISCAS'85 `.bench` format, the tool:

1. Parses the netlist into a directed graph, where each gate's output is a node and each input-to-gate connection is a directed edge.
2. Weights each edge by the fan-out count of its source signal (a signal driving more downstream gates is modeled as adding more delay).
3. Runs Dijkstra's algorithm from a specified input pin to a specified output pin to find the path of minimum total delay.
4. Prints the minimum delay and the exact signal path taken.

## Build

```bash
make
```

This runs `g++ -std=c++17 iscas.cpp -o iscas` and produces an `iscas` executable.

## Usage

```bash
./iscas <netlist.bench> <start_input_pin> <end_output_pin>
```

Example, using the standard ISCAS'85 `c17` benchmark circuit:

```
INPUT(1)
INPUT(2)
INPUT(3)
INPUT(6)
INPUT(7)
OUTPUT(22)
OUTPUT(23)
10 = NAND(1, 3)
11 = NAND(3, 6)
16 = NAND(2, 11)
19 = NAND(11, 7)
22 = NAND(10, 16)
23 = NAND(16, 19)
```

```bash
./iscas c17.bench 1 22
```

```
Minimum delay from 1 to 22 is: 2
Path: 1 -> 10 -> 22
```

```bash
./iscas c17.bench 3 23
```

```
Minimum delay from 3 to 23 is: 5
Path: 3 -> 11 -> 19 -> 23
```

Both results were verified by hand against the fan-out weighting rule above (e.g. signal `1` has a fan-out of 1 and feeds gate `10`, which also has a fan-out of 1 and feeds gate `22`, giving a total delay of 1 + 1 = 2).

## Input format

The tool expects the standard ISCAS'85 `.bench` netlist format:

- `INPUT(signal)` declares a primary input pin
- `OUTPUT(signal)` declares a primary output pin
- `gate_name = GATE_TYPE(input1, input2, ...)` declares a gate and its fan-in signals
- Lines starting with `#` are treated as comments

This format is used by the standard ISCAS'85 benchmark circuit suite (`c17`, `c432`, `c880`, etc.).

## Error handling

The tool validates its inputs before running:

- Wrong number of command-line arguments
- Netlist file not found
- Start signal not declared as an `INPUT`
- End signal not declared as an `OUTPUT`
- Signal not present anywhere in the netlist
- No path exists between the given start and end signals (e.g. the start signal has no fan-out)

Each of these produces a specific error message and a non-zero exit code rather than an unhandled crash.

## Background

Written as a personal/coursework systems project to explore graph algorithms in the context of digital circuit timing analysis. Full C++ implementation, no external dependencies beyond the standard library.
