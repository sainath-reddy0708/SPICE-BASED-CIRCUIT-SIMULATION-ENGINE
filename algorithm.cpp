
#include "project.h"
#include <cmath>
#include <algorithm>

SimulationResult simulateCircuit(const Circuit& circuit) {

    SimulationResult result;
    result.success = false;

    int nodeCount = static_cast<int>(circuit.nodes.size());

    int voltageCount = 0;

    for (const auto& component : circuit.components) {
        if (component.type == 'V') {
            voltageCount++;
        }
    }

    int matrixSize = nodeCount + voltageCount;

    if (matrixSize == 0) {
        return result;
    }

    vector<vector<double>> A(
        matrixSize, vector<double>(matrixSize, 0.0)
    );

    vector<double> B(matrixSize, 0.0);

    auto nodeIndex = [&](const string& node) -> int {
        if (node == "0" || node == "GND" ||
            node == "gnd") {
            return -1;
        }

        for (int i = 0; i < nodeCount; i++) {
            if (circuit.nodes[i] == node) {
                return i;
            }
        }

        return -1;
    };

    int voltageIndex = nodeCount;

    for (const auto& c : circuit.components) {

        int n1 = nodeIndex(c.node1);
        int n2 = nodeIndex(c.node2);

        if (c.type == 'R') {

            if (c.value <= 0.0) {
                return result;
            }

            double g = 1.0 / c.value;

            if (n1 >= 0) A[n1][n1] += g;
            if (n2 >= 0) A[n2][n2] += g;

            if (n1 >= 0 && n2 >= 0) {
                A[n1][n2] -= g;
                A[n2][n1] -= g;
            }
        }

        else if (c.type == 'I') {

            if (n1 >= 0) B[n1] -= c.value;
            if (n2 >= 0) B[n2] += c.value;
        }

        else if (c.type == 'V') {

            int k = voltageIndex++;

            if (n1 >= 0) {
                A[n1][k] += 1.0;
                A[k][n1] += 1.0;
            }

            if (n2 >= 0) {
                A[n2][k] -= 1.0;
                A[k][n2] -= 1.0;
            }

            B[k] = c.value;
        }

        else {
            return result;
        }
    }

    // Gaussian elimination with partial pivoting

    for (int i = 0; i < matrixSize; i++) {

        int pivot = i;

        for (int j = i + 1; j < matrixSize; j++) {
            if (fabs(A[j][i]) > fabs(A[pivot][i])) {
                pivot = j;
            }
        }

        if (fabs(A[pivot][i]) < 1e-12) {
            return result;
        }

        swap(A[i], A[pivot]);
        swap(B[i], B[pivot]);

        double divisor = A[i][i];

        for (int j = i; j < matrixSize; j++) {
            A[i][j] /= divisor;
        }

        B[i] /= divisor;

        for (int j = 0; j < matrixSize; j++) {

            if (j == i) continue;

            double factor = A[j][i];

            for (int k = i; k < matrixSize; k++) {
                A[j][k] -= factor * A[i][k];
            }

            B[j] -= factor * B[i];
        }
    }

    result.nodeVoltages.assign(B.begin(),
                               B.begin() + nodeCount);

    result.voltageSourceCurrents.assign(
        B.begin() + nodeCount, B.end()
    );

    result.success = true;

    return result;
}
