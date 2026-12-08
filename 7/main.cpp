#include <cstdlib>
#include <fstream>
#include <iostream>
#include <numeric>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

enum class location_type { DECLARATION, OFFSET, BETWEEN };

struct location_description {
    location_type type;
    string from = "";
    string to = "";
    double x = -1;
    double y = -1;
};

pair<double, double>
dfs(const string &location, unordered_map<string, pair<double, double>> &memo,
    unordered_map<string, vector<location_description>> &locations,
    unordered_set<string> &in_transit) {

    if (memo.count(location)) {
        return memo[location];
    }

    if (in_transit.count(location))
        return {-1, -1};

    in_transit.insert(location);

    bool done = false;

    for (auto &desc : locations[location]) {
        if (done)
            break;

        if (desc.type == location_type::DECLARATION) {
            memo[location] = {desc.x, desc.y};
            done = true;
        } else if (desc.type == location_type::OFFSET) {
            auto pair = dfs(desc.from, memo, locations, in_transit);
            if (pair.first == -1 && pair.second == -1) {
                continue;
            }
            memo[location] = {pair.first + desc.x, pair.second + desc.y};
            done = true;
        } else if (desc.type == location_type::BETWEEN) {
            auto pair1 = dfs(desc.from, memo, locations, in_transit);
            if (pair1.first == -1 && pair1.second == -1) {
                continue;
            }
            auto pair2 = dfs(desc.to, memo, locations, in_transit);
            if (pair2.first == -1 && pair2.second == -1) {
                continue;
            }
            memo[location] = {(pair1.first + pair2.first) / 2.0,
                              (pair1.second + pair2.second) / 2.0};
            done = true;
        }
    }
    in_transit.erase(location);

    return memo[location];
}

pair<double, double>
part1(unordered_map<string, vector<location_description>> &locations) {
    unordered_map<string, pair<double, double>> memo;
    unordered_set<string> in_transit;
    return dfs("SHOVEL", memo, locations, in_transit);
}

pair<double, double>
part2(unordered_map<string, location_description> &locations,
      unordered_map<string, int> &location_idx) {
    vector<vector<double>> rows;
    int column_size = location_idx.size() + 2;

    for (const auto &[location, description] : locations) {
        vector<double> row(column_size);

        if (description.type == location_type::BETWEEN) {
            row[location_idx[location]] = 2;
            row[location_idx[description.from]] = -1;
            row[location_idx[description.to]] = -1;
        } else if (description.type == location_type::DECLARATION) {
            row[location_idx[location]] = 1;
            row[column_size - 2] = description.x;
            row[column_size - 1] = description.y;
        } else {
            row[location_idx[location]] = 1;
            row[location_idx[description.from]] = -1;
            row[column_size - 2] = -description.x;
            row[column_size - 1] = -description.y;
        }

        rows.push_back(row);
    }

    for (int c = 0; c < column_size - 2; ++c) {
        for (int r = 0; r <= c; ++r) {
            if (rows[r][c] > 0) {
                swap(rows[c], rows[r]);
                break;
            }
        }
        double scale = 1 / (rows[c][c]);
        for (auto &item : rows[c]) {
            item *= scale;
        }

        // double f = rows[r][c];

        for (int r = 0; r < rows.size(); ++r) {
            if (r == c)
                continue;
        }
    }

    return {};
}

pair<double, double> parse_pair(string &pair_str) {
    size_t idx = pair_str.find(",");
    return {stoi(pair_str.substr(0, idx)), stoi(pair_str.substr(idx + 1))};
}

int main() {
    ifstream file("input.txt");
    string line;

    int idx = 0;
    unordered_map<string, int> location_idx;
    unordered_map<string, vector<location_description>> locations;
    vector<vector<string>> input;

    while (getline(file, line)) {
        vector<string> parts;
        string curr = "";
        for (int i = 0; i <= line.size(); ++i) {
            if (i == line.size() || line[i] == ' ') {
                parts.push_back(curr);
                curr.clear();
            } else {
                curr += line[i];
            }
        }
        input.push_back(parts);
    }

    for (auto &parts : input) {
        location_idx[parts[0]] = idx++;

        if (parts.size() == 4) { // declaration
            auto cord = parse_pair(parts.back());
            locations[parts[0]].push_back({
                .type = location_type::DECLARATION,
                .x = cord.first,
                .y = cord.second,
            });
        } else if (parts.size() == 5) { // offset
            auto cord = parse_pair(parts[2]);

            locations[parts[0]].push_back({
                .type = location_type::OFFSET,
                .from = parts.back(),
                .x = cord.first,
                .y = cord.second,
            });

        } else { // between
            locations[parts[0]].push_back({.type = location_type::BETWEEN,
                                           .from = parts[3],
                                           .to = parts[5]});
        }
    }

    auto p1_ans = part1(locations);
    cout << "part1: " << p1_ans.first << "," << p1_ans.second << '\n';

    auto p2_ans = part2(locations, location_idx);
    cout << "part2: " << p2_ans.first << "," << p2_ans.second << '\n';
}
