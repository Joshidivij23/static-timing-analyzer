#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <algorithm>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 4) {
        cout << "Incorrect number of arguments" << endl;
        return 1;
    }

    string filename = argv[1];
    string start = argv[2];
    string end = argv[3];

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Wrong file name" << endl;
        return 1;
    }


    unordered_set<string> inputPins, outputPins;
    unordered_map<string, vector<string>> rawGraph;
    unordered_map<string, int> fanoutCount;
    string line;
    while (getline(file, line)) {
    if (line.empty() || line[0] == '#') continue;

    if (line.find("INPUT(") != string::npos) {
        string var = line.substr(line.find("(") + 1);
        var = var.substr(0, var.find(")"));
        inputPins.insert(var);
    } else if (line.find("OUTPUT(") != string::npos) {
        string var = line.substr(line.find("(") + 1);
        var = var.substr(0, var.find(")"));
        outputPins.insert(var);
    } else if (line.find('=') != string::npos) {
        string lhs = line.substr(0, line.find('='));
        lhs.erase(remove_if(lhs.begin(), lhs.end(), ::isspace), lhs.end());
        string rhs = line.substr(line.find('(') + 1);
        rhs = rhs.substr(0, rhs.find(')'));

        stringstream ss(rhs);
        string input;
        while (getline(ss, input, ',')) {
            input.erase(remove_if(input.begin(), input.end(), ::isspace), input.end());
            rawGraph[input].push_back(lhs);
            fanoutCount[input]++;
        }
    }
}

// ==== Validation of signals ====

if (inputPins.find(start) == inputPins.end()) {
    cout << "Signal " << start << " is not an input pin" << endl;
    return 1;
}

if (outputPins.find(end) == outputPins.end()) {
    cout << "Signal " << end << " is not an output pin" << endl;
    return 1;
}

//To Check if signals actually exist in the netlist
unordered_set<string> allSignals;
for (const auto& [from, toList] : rawGraph) {
    allSignals.insert(from);
    for (const auto& dst : toList) {
        allSignals.insert(dst);
    }
}
allSignals.insert(inputPins.begin(), inputPins.end());
allSignals.insert(outputPins.begin(), outputPins.end());

if (allSignals.find(start) == allSignals.end()) {
    cout << "Signal " << start << " not found in file " << filename << endl;
    return 1;
}
if (allSignals.find(end) == allSignals.end()) {
    cout << "Signal " << end << " not found in file " << filename << endl;
    return 1;
}

unordered_map<string, vector<pair<string, int>>> weightedGraph;

for (const auto& [src, dstList] : rawGraph) {
    for (const auto& dst : dstList) {
        weightedGraph[src].push_back({dst, fanoutCount[src]});
    }
}


// === Dijkstra's Algorithm ===

unordered_map<string, int> distance;
unordered_map<string, string> previous;

// Initialize all distances to infinity
for (const auto& node : allSignals) {
    distance[node] = numeric_limits<int>::max();
}
distance[start] = 0;

using pii = pair<int, string>;
priority_queue<pii, vector<pii>, greater<pii>> pq;
pq.push({0, start});

while (!pq.empty()) {
    auto [dist, current] = pq.top();
    pq.pop();

    if (current == end) break;

    if (dist > distance[current]) continue; // Already visited with shorter path

    for (const auto& [neighbor, delay] : weightedGraph[current]) {
        int newDist = distance[current] + delay;
        if (newDist < distance[neighbor]) {
            distance[neighbor] = newDist;
            previous[neighbor] = current;
            pq.push({newDist, neighbor});
        }
    }
}
if (distance[end] == numeric_limits<int>::max()) {
    cout << "No path found from " << start << " to " << end << endl;
    return 1;
}

cout << "Minimum delay from " << start << " to " << end << " is: " << distance[end] << endl;

// Reconstruct path
vector<string> path;
string current = end;
while (current != start) {
    path.push_back(current);
    current = previous[current];
}
path.push_back(start);
reverse(path.begin(), path.end());

cout << "Path: ";
for (const auto& node : path) {
    cout << node;
    if (node != end) cout << " -> ";
}
cout << endl;

return 0;
}
