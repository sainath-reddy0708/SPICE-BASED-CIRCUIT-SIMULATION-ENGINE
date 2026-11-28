
#ifndef PROJECT_H
#define PROJECT_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Component {
    char type;
    string name;
    string node1;
    string node2;
    double value;
};

struct Circuit {
    vector<Component> components;
    vector<string> nodes;
};

struct SimulationResult {
    vector<double> nodeVoltages;
    vector<double> voltageSourceCurrents;
    bool success;
};

bool loadCircuit(const string& filename, Circuit& circuit);

void addNode(Circuit& circuit, const string& node);

SimulationResult simulateCircuit(const Circuit& circuit);

void displayResults(const Circuit& circuit,
                    const SimulationResult& result);

bool runTests();

#endif
