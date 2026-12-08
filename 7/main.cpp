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

enum class location_type { DECLARATION, OFFSET, EQUAL, BETWEEN, DERIVED };

struct location_description {
    location_type type;
    string from = "";
    string to = "";
    int x = INT_MAX;
    int y = INT_MAX;
};

optional<pair<int, int>>
dfs(const string &location, unordered_map<string, pair<int, int>> &memo,
    unordered_map<string, vector<location_description>> &locations,
    unordered_set<string> &in_transit) {

    if (memo.count(location)) {
        return memo[location];
    }

    if (in_transit.count(location))
        return nullopt;

    cout << location << endl;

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
            if (pair.has_value()) {
                memo[location] = {pair->first + desc.x, pair->second + desc.y};
                done = true;
            }
        } else if (desc.type == location_type::BETWEEN) {
            auto pair1 = dfs(desc.from, memo, locations, in_transit);
            auto pair2 = dfs(desc.to, memo, locations, in_transit);
            if (pair1.has_value() && pair2.has_value()) {
                memo[location] = {(pair1->first + pair2->first) / 2,
                                  (pair1->second + pair2->second) / 2};
                done = true;
            }
        } else if (desc.type == location_type::DERIVED) {
            auto pair1 = dfs(desc.from, memo, locations, in_transit);
            auto pair2 = dfs(desc.to, memo, locations, in_transit);
            if (pair1.has_value() && pair2.has_value()) {
                memo[location] = {2 * pair1->first - pair2->first,
                                  2 * pair1->second - pair2->second};
                done = true;
            }
        } else if (desc.type == location_type::EQUAL) {
            auto pair = dfs(desc.from, memo, locations, in_transit);
            if (pair.has_value()) {
                memo[location] = *pair;
                cout << "from equal" << endl;
                done = true;
            }
        }
    }

    in_transit.erase(location);

    if (!done) {
        throw runtime_error("could not solve for location");
        return nullopt;
    }

    cout << location << " " << memo[location].first << ","
         << memo[location].second << endl;

    return memo[location];
};

pair<int, int>
solve(unordered_map<string, vector<location_description>> &locations,
      string target) {
    unordered_map<string, pair<int, int>> memo;
    unordered_set<string> in_transit;
    auto res = dfs(target, memo, locations, in_transit);
    if (res.has_value()) {
        return *res;
    }
    return {-1, -1};
}

pair<int, int> parse_pair(string &pair_str) {
    size_t idx = pair_str.find(",");
    return {stoi(pair_str.substr(0, idx)), stoi(pair_str.substr(idx + 1))};
}

int main() {
    ifstream file("input.txt");
    string line;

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
            locations[parts.back()].push_back({
                .type = location_type::OFFSET,
                .from = parts.front(),
                .x = -cord.first,
                .y = -cord.second,
            });

        } else { // between
            locations[parts[0]].push_back({.type = location_type::BETWEEN,
                                           .from = parts[3],
                                           .to = parts[5]});

            locations[parts[3]].push_back({
                .type = location_type::DERIVED,
                .from = parts.front(),
                .to = parts.back(),
            });

            locations[parts.back()].push_back({
                .type = location_type::DERIVED,
                .from = parts.front(),
                .to = parts[3],
            });
        }
    }

    for (auto &[location, edges] : locations) {
        sort(edges.begin(), edges.end(),
             [](const location_description &a, const location_description &b) {
                 return a.type < b.type;
             });

        vector<location_description> derived;
        for (auto &e : edges) {
            if (e.type == location_type::DERIVED)
                derived.push_back(e);
        }
        for (int i = 0; i < derived.size(); ++i) {
            for (int j = i + 1; j < derived.size(); ++j) {
                if (derived[i].from == derived[j].from) {
                    locations[derived[i].to].push_back({.from = derived[j].to});
                    locations[derived[j].to].push_back({.from = derived[i].to});
                }
            }
        }
    }

    // auto p1_ans = solve(locations, "SHOVEL");
    // cout << "part1: " << p1_ans.first << "," << p1_ans.second << '\n';

    auto p2_ans = solve(locations, "SWGNWM");
    cout << "part2: " << p2_ans.first << "," << p2_ans.second << '\n';
}
