
# SPICE-Based Circuit Simulation Engine

## Description

SPICE-Based Circuit Simulation Engine is a C++ project designed
to analyze simple linear DC electrical circuits.

It uses Modified Nodal Analysis (MNA) and Gaussian Elimination
to calculate node voltages and voltage source currents.

## Features

- Reads circuit netlists from text files.
- Supports resistors.
- Supports independent voltage sources.
- Supports independent current sources.
- Uses Modified Nodal Analysis (MNA).
- Solves circuit equations using Gaussian Elimination.
- Displays calculated node voltages.
- Includes sample input and output files.
- Includes a basic test program.

## Technologies Used

- Programming Language: C++
- Compiler: GCC / G++
- Standard: C++17
- Algorithm: Gaussian Elimination
- Circuit Analysis: Modified Nodal Analysis (MNA)
- Build Tool: GNU Make
- Version Control: Git and GitHub

## Repository Structure

SPICE-Based-Circuit-Simulation-Engine/
│
├── src/
│   ├── main.cpp
│   ├── algorithm.cpp
│   └── utilities.cpp
│
├── include/
│   └── project.h
│
├── tests/
│   └── test.cpp
│
├── data/
│   ├── sample_input.txt
│   └── sample_output.txt
│
├── docs/
│   └── working_principle.md
│
├── README.md
├── Makefile
└── LICENSE

## Compilation

Clone the repository:

```bash
git clone https://github.com/your-username/SPICE-Based-Circuit-Simulation-Engine.git
```

Navigate into the project:

```bash
cd SPICE-Based-Circuit-Simulation-Engine
```

Compile the project:

```bash
make
```

## Execution

Run the simulator:

```bash
./spice_simulator
```

To specify a different netlist:

```bash
./spice_simulator data/sample_input.txt
```

## Testing

Run the test program:

```bash
make test
```

## Sample Circuit

```text
V1 N1 0 10
R1 N1 N2 1000
R2 N2 0 2000
```

## Expected Results

```text
Voltage at node N1 = 10.0000 V
Voltage at node N2 = 6.6667 V
```

## Working Principle
The simulator reads the circuit netlist, identifies
the components and connection nodes, constructs
Modified Nodal Analysis equations, solves the
resulting matrix using Gaussian Elimination,
and displays the calculated electrical values.

Refer to docs/working_principle.md for details.

## Applications
- Electrical Circuit Analysis: Used to calculate node voltages and source currents in basic linear DC circuits.
- Circuit Design Verification: Helps verify simple circuit designs before implementing them in hardware.
- Academic Learning: Supports students in understanding Modified Nodal Analysis (MNA) and electrical circuit simulation concepts.
- Electronic System Prototyping: Assists in evaluating resistor networks and independent voltage and current source configurations.
- Numerical Algorithm Development: Demonstrates the application of Gaussian Elimination and matrix-solving techniques in electrical engineering problems.

## Scope
- Provides basic DC analysis of linear circuits containing resistors and independent sources.
- Demonstrates automated circuit equation generation and numerical solving using MNA.

## Limitations
1. Supports only linear DC circuit analysis.
2. Does not support capacitors and inductors.
3. Does not support AC frequency-domain analysis.
4. Does not include semiconductor device models such as diodes and transistors.
5. Does not support transient analysis or advanced SPICE netlist features.

## Author 
Sainath Reddy

## Language
C++ Programming language

## Domain
Electronics and Communication Engineering

## License
Released under the MIT License.see LICENSE
