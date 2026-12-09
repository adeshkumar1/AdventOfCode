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

void print_mat(vector<vector<double>> &rows) {
    for (auto &row : rows) {
        for (int i = 0; i < row.size() - 2; ++i) {
            cout << row[i] << " ";
        }
        // cout << accumulate(row.begin(), row.end() - 2, 0.0) << " ";
        cout << " | " << row[row.size() - 2] << " " << row[row.size() - 1];
        cout << endl;
    }
}

pair<double, double>
part2(unordered_map<string, vector<location_description>> &locations,
      unordered_map<string, int> &location_idx) {
    vector<vector<double>> rows;
    int column_size = location_idx.size() + 2;

    for (const auto &[location, descriptions] : locations) {
        for (auto &description : descriptions) {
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
                row[column_size - 2] = description.x;
                row[column_size - 1] = description.y;
            }

            rows.push_back(row);
        }
    }

    int row_size = rows.size();

    for (int r = 0, c = 0; r < row_size && c < column_size - 2; ++r, ++c) {
        int to_swap = INT_MAX;

        for (int swap_row = r; swap_row < row_size; ++swap_row) {
            if (rows[swap_row][c] != 0) {
                to_swap = swap_row;
                break;
            }
        }

        if (to_swap == INT_MAX) { // all rows have 0 for this col
            r--;
            continue;
        }

        swap(rows[to_swap], rows[r]);

        double scalar = 1.0 / (rows[r][c]);
        for (double &val : rows[r]) {
            val *= scalar;
        }

        for (int row_to_zero = 0; row_to_zero < row_size; ++row_to_zero) {
            if (row_to_zero == r)
                continue;

            double orig_row_scalar = rows[row_to_zero][c];
            for (int i = 0; i < rows[row_to_zero].size(); ++i) {
                rows[row_to_zero][i] -= orig_row_scalar * rows[r][i];
            }
        }
    }

    // print_mat(rows);

    for (auto &row : rows) {
        if (row[location_idx["X"]] != 0.0) {
            // for (auto &v : row) {
            //     cout << v << " ";
            // }
            return {row[row.size() - 2], row[row.size() - 1]};
        }
    }

    return {};
}

pair<double, double> parse_pair(string &pair_str) {
    size_t idx = pair_str.find(',');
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
        if (!location_idx.count(parts[0])) {
            location_idx[parts[0]] = idx++;
        }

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

            if (!location_idx.count(parts.back())) {
                location_idx[parts.back()] = idx++;
            }

        } else { // between
            locations[parts[0]].push_back({.type = location_type::BETWEEN,
                                           .from = parts[3],
                                           .to = parts[5]});

            if (!location_idx.count(parts[3])) {
                location_idx[parts[3]] = idx++;
            }
            if (!location_idx.count(parts[5])) {
                location_idx[parts[5]] = idx++;
            }
        }
    }

    // auto p1_ans = part1(locations);
    // cout << "part1: " << p1_ans.first << "," << p1_ans.second << '\n';

    auto p2_ans = part2(locations, location_idx);
    cout << endl << "part2: " << p2_ans.first << "," << p2_ans.second << '\n';
}
