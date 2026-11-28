
# Working Principle

## 1. Circuit Input

The simulator accepts electrical circuit descriptions
through a text-based netlist.

Each component is represented using its name,
two connection nodes, and component value.

Example:

V1 N1 0 10
R1 N1 N2 1000
R2 N2 0 2000

## 2. Component Identification

The program identifies the circuit components
based on their names.

- R: Resistor
- V: Independent voltage source
- I: Independent current source

## 3. Node Identification

All circuit nodes are identified and stored.
Node 0 represents the ground reference.

## 4. Modified Nodal Analysis (MNA)

The simulator constructs a system of linear
equations using Modified Nodal Analysis.

The circuit equations are represented as:

Gx = b

Where:

- G = Circuit conductance matrix
- x = Unknown node voltages and voltage source currents
- b = Independent source vector

## 5. Gaussian Elimination

Gaussian elimination with partial pivoting
is used to solve the matrix equations.

The resulting values represent the unknown
node voltages and voltage source currents.

## 6. Output Generation

The calculated node voltages and voltage
source currents are displayed in the terminal.

## 7. Simulation Result

The simulator provides numerical results
for supported linear DC circuits.
