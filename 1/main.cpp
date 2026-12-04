#include <fstream>
#include <ios>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int part1(const vector<pair<int, int>> &ids) {
    int size = ids.size();
    return ids[size - 1].first * ids[size - 2].first * ids[size - 3].first;
}

int part2(const vector<pair<int, int>> &ids) {
    return ids[0].first * ids[1].first * ids[2].first;
}

int main() {
    ifstream file("input.txt");

    unordered_map<int, int> ids_count;

    string line;
    while (getline(file, line)) {
        ids_count[stoi(line)]++;
    }

    vector<pair<int, int>> sorted_ids_count(ids_count.begin(), ids_count.end());
    sort(sorted_ids_count.begin(), sorted_ids_count.end(),
         [](const pair<int, int> &a, const pair<int, int> &b) {
             return a.second < b.second;
         });

    cout << "part1: " << part1(sorted_ids_count) << '\n';
    cout << "part2: " << part2(sorted_ids_count) << '\n';
}
