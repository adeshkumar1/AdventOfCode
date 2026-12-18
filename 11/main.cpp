#include <algorithm>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

enum class EquationType {
    ADDITION,
    SUBTRACTION,
};

enum class CmpType {
    GREATER,
    LESS,
};

struct Equation {
    EquationType type;
    long long num;
    long long conditional_num;
    bool conditional;
    function<bool(long long, long long)> cmp;
    CmpType cmp_type;
    string line;
};

struct Range {
    long long min;
    long long max;

    Range(long long min, long long max) : min(min), max(max) {}

    bool operator<(const Range &other) {
        if (min == other.min) {
            return max < other.max;
        }
        return min < other.min;
    }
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
    vector<Range> ranges = {{2026, 2026}};

    for (auto eq = equations.rbegin(); eq != equations.rend(); ++eq) {
        vector<Range> new_ranges;

        for (auto &[min_val, max_val] : ranges) {
            long long reversed_min = reverse_apply(*eq, min_val);
            long long reversed_max = reverse_apply(*eq, max_val);

            if (reversed_max < reversed_min)
                swap(reversed_min, reversed_max);

            if (eq->conditional) {
                if (eq->cmp_type == CmpType::LESS) {
                    if (eq->cmp(reversed_min, eq->conditional_num) &&
                        eq->cmp(reversed_max, eq->conditional_num)) {
                        new_ranges.emplace_back(reversed_min, reversed_max);
                    } else if (eq->cmp(reversed_min, eq->conditional_num) &&
                               !eq->cmp(reversed_max, eq->conditional_num)) {
                        new_ranges.emplace_back(reversed_min,
                                                eq->conditional_num - 1);
                    }

                    if (!eq->cmp(min_val, eq->conditional_num) &&
                        !eq->cmp(max_val, eq->conditional_num)) {
                        new_ranges.emplace_back(min_val, max_val);
                    } else if (eq->cmp(min_val, eq->conditional_num) &&
                               !eq->cmp(max_val, eq->conditional_num)) {
                        new_ranges.emplace_back(eq->conditional_num, max_val);
                    }
                } else {
                    if (eq->cmp(reversed_min, eq->conditional_num) &&
                        eq->cmp(reversed_max, eq->conditional_num)) {
                        new_ranges.emplace_back(reversed_min, reversed_max);
                    } else if (!eq->cmp(reversed_min, eq->conditional_num) &&
                               eq->cmp(reversed_max, eq->conditional_num)) {
                        new_ranges.emplace_back(eq->conditional_num + 1,
                                                reversed_max);
                    }

                    if (!eq->cmp(min_val, eq->conditional_num) &&
                        !eq->cmp(max_val, eq->conditional_num)) {
                        new_ranges.emplace_back(min_val, max_val);
                    } else if (!eq->cmp(min_val, eq->conditional_num) &&
                               eq->cmp(max_val, eq->conditional_num)) {
                        new_ranges.emplace_back(min_val, eq->conditional_num);
                    }
                }
            } else {
                new_ranges.emplace_back(reversed_min, reversed_max);
            }
        }

        std::sort(new_ranges.begin(), new_ranges.end());
        vector<Range> tmp;

        for (auto &[a, b] : new_ranges) {
            if (tmp.empty() || tmp.back().max + 1 < a) {
                tmp.emplace_back(a, b);
            } else {
                auto &back = tmp.back();
                back = {min(a, back.min), max(b, back.max)};
            }
        }

        ranges = tmp;
    }

    return accumulate(ranges.begin(), ranges.end(), 0LL,
                      [](long long acc, const Range &item) {
                          return acc + item.max - item.min + 1;
                      });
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
        eq.line = line;
        eq.conditional = false;

        if (parts.size() == 9) { // condiitonal
            if (parts[7] == "<") {
                eq.cmp = less<>{};
                eq.cmp_type = CmpType::LESS;
            } else {
                eq.cmp = greater<>{};
                eq.cmp_type = CmpType::GREATER;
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
    std::cout << "part1: " << res << '\n';

    res = part2(equations);
    std::cout << "part2: " << res << '\n';

    return 0;
}