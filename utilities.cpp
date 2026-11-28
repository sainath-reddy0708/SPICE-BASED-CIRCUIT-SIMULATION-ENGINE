
#include "project.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

void addNode(Circuit& circuit, const string& node) {

    if (node == "0" || node == "GND" ||
        node == "gnd") {
        return;
    }

    if (find(circuit.nodes.begin(),
             circuit.nodes.end(), node)
             == circuit.nodes.end()) {

        circuit.nodes.push_back(node);
    }
}

bool loadCircuit(const string& filename, Circuit& circuit) {

    ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    string line;

    while (getline(file, line)) {

        if (line.empty() || line[0] == '*' ||
            line[0] == '#') {
            continue;
        }

        stringstream ss(line);

        Component c;

        if (!(ss >> c.name >> c.node1
                 >> c.node2 >> c.value)) {
            continue;
        }

        if (c.name.empty()) continue;

        c.type = toupper(c.name[0]);

        if (c.type != 'R' &&
            c.type != 'V' &&
            c.type != 'I') {
            return false;
        }

        if (c.value < 0.0 ||
            (c.type == 'R' && c.value == 0.0)) {
            return false;
        }

        c.type = c.type;

        addNode(circuit, c.node1);
        addNode(circuit, c.node2);

        circuit.components.push_back(c);
    }

    return !circuit.components.empty();
}

void displayResults(const Circuit& circuit,
                    const SimulationResult& result) {

    cout << "\n========== SIMULATION RESULTS ==========\n";

    cout << fixed << setprecision(4);

    for (size_t i = 0;
         i < circuit.nodes.size(); i++) {

        cout << "Voltage at node "
             << circuit.nodes[i] << " = "
             << result.nodeVoltages[i]
             << " V\n";
    }

    cout << "\nVoltage Source Currents:\n";

    for (size_t i = 0;
         i < result.voltageSourceCurrents.size(); i++) {

        cout << "Voltage Source " << i + 1
             << " Current = "
             << result.voltageSourceCurrents[i]
             << " A\n";
    }

    cout << "========================================\n";
}
