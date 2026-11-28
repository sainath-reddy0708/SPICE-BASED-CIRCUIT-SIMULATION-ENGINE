
#include "project.h"

int main(int argc, char* argv[]) {

    cout << "====================================\n";
    cout << " SPICE-Based Circuit Simulation Engine\n";
    cout << "====================================\n";

    string filename = "data/sample_input.txt";

    if (argc > 1) {
        filename = argv[1];
    }

    Circuit circuit;

    if (!loadCircuit(filename, circuit)) {
        cerr << "Error: Unable to load circuit file.\n";
        return 1;
    }

    cout << "\nCircuit loaded successfully.\n";
    cout << "Components: " << circuit.components.size() << "\n";
    cout << "Nodes: " << circuit.nodes.size() << "\n";

    SimulationResult result = simulateCircuit(circuit);

    if (!result.success) {
        cerr << "Simulation failed.\n";
        return 1;
    }

    displayResults(circuit, result);

    cout << "\nSimulation completed successfully.\n";

    return 0;
}
