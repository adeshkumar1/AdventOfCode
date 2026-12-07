#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

int bfs(unordered_map<int, vector<int>> &adj, int source) {
    int dist = 0;
    deque<int> bfs_queue;
    bfs_queue.push_back(source);

    unordered_set<int> visited;
    visited.insert(source);

    while (!bfs_queue.empty()) {
        int size = bfs_queue.size();
        while (size--) {
            auto light = bfs_queue.front();
            bfs_queue.pop_front();

            for (const auto &nei : adj[light]) {
                if (!visited.count(nei)) {
                    bfs_queue.push_back(nei);
                    visited.insert(nei);
                }
            }
        }
        dist++;
    }

    return dist;
}

int part1(unordered_map<int, vector<int>> connections) {
    int light_res = 0;
    int dist = INT_MAX;

    for (const auto &[light, _] : connections) {
        int d = bfs(connections, light);
        if (d < dist) {
            dist = d;
            light_res = light;
        }
    }

    return light_res;
}

int main() {
    ifstream file("input.txt");
    string line;

    unordered_map<int, vector<int>> adj;

    while (getline(file, line)) {
        int idx = line.find('-');
        int light = stoi(line.substr(0, idx));
        vector<int> connected_lights;
        string curr = "";
        // cout << "light " << light << endl;
        for (int i = idx + 1; i <= line.size(); ++i) {
            if (i == line.size() || line[i] == ',') {
                // cout << stoi(curr) << " ";
                connected_lights.push_back(stoi(curr));
                curr.clear();
            } else {
                curr += line[i];
            }
        }
        for (int connected_light : connected_lights) {
            adj[light].push_back(connected_light);
            adj[connected_light].push_back(light);
        }
        // cout << endl;
    }

    cout << "part1: " << part1(adj) << '\n';
    // cout << "part2: " << part2(buttons) << '\n';
}
