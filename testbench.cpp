
#include "project.h"
#include <cmath>

bool runTests() {

    Circuit circuit;

    addNode(circuit, "N1");
    addNode(circuit, "N2");

    circuit.components.push_back(
        {'V', "V1", "N1", "0", 10.0}
    );

    circuit.components.push_back(
        {'R', "R1", "N1", "N2", 1000.0}
    );

    circuit.components.push_back(
        {'R', "R2", "N2", "0", 2000.0}
    );

    SimulationResult result = simulateCircuit(circuit);

    if (!result.success) {
        return false;
    }

    if (fabs(result.nodeVoltages[0] - 10.0) > 1e-6) {
        return false;
    }

    if (fabs(result.nodeVoltages[1] - 6.6666667) > 1e-5) {
        return false;
    }

    return true;
}

int main() {

    if (runTests()) {
        cout << "All tests passed successfully!\n";
        return 0;
    }

    cout << "Test failed!\n";
    return 1;
}
