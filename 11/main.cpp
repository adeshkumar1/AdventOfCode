#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

enum class EquationType {
    ADDITION,
    SUBTRACTION,
};

struct Equation {
    EquationType type;
    long long num;
    long long conditional_num;
    bool conditional;
    function<bool(long long, long long)> cmp;
};

long long part1(vector<Equation> &equations, long long acc = 2026) {
    for (auto &equation : equations) {
        if (equation.conditional &&
            !equation.cmp(acc, equation.conditional_num)) {
            continue;
        }

        if (equation.type == EquationType::ADDITION) {
            acc += equation.num;
        } else {
            acc = equation.num - acc;
        }
    }

    return acc;
}

long long reverse_apply(const Equation &eq, long long resulting_value) {
    if (eq.type == EquationType::ADDITION) {
        return resulting_value - eq.num;
    } else {
        return eq.num - resulting_value;
    }
}

long long part2(vector<Equation> &equations) {
    deque<int> bfs = {2026};
    int eq_count = 200;
    for (auto eq = equations.rbegin(); eq != equations.rend(); ++eq) {
        int size = bfs.size();

        cout << "starting: " << eq_count-- << endl;
        cout << "the size is: " << size << endl;

        unordered_set<int> visited;
        while (size--) {
            int num = bfs.front();
            bfs.pop_front();

            vector<int> nums_to_add;

            if (eq->conditional) { // seperate branches
                // true
                long long res = reverse_apply(*eq, num);
                if (eq->cmp(res, eq->conditional_num)) {
                    nums_to_add.push_back(res);
                }
                // false
                if (!eq->cmp(num, eq->conditional_num) && !visited.count(num)) {
                    nums_to_add.push_back(num);
                }
            } else {
                long long res = reverse_apply(*eq, num);
                nums_to_add.push_back(res);
            }

            for (int num : nums_to_add) {
                if (!visited.count(num)) {
                    bfs.push_back(num);
                    visited.insert(num);
                }
            }
        }
    }

    return bfs.size();
}

int main() {
    ifstream file("input.txt");
    string line;

    vector<Equation> equations;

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

        Equation eq;
        eq.conditional = false;

        if (parts.size() == 9) { // condiitonal
            if (parts[7] == "<") {
                eq.cmp = less<>{};
            } else {
                eq.cmp = greater<>{};
            }
            eq.conditional_num = stoll(parts.back());
            eq.conditional = true;
        }

        try {
            eq.num = stoll(parts[2]);
            eq.type = EquationType::SUBTRACTION;
        } catch (...) {
            eq.num = stoll(parts[4]);
            eq.type = EquationType::ADDITION;
        }

        equations.push_back(eq);
    }

    long long res = part1(equations);
    cout << "part1: " << res << '\n';

    res = part2(equations);
    cout << "part2: " << res << '\n';

    return 0;
}