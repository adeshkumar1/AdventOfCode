#include <fstream>
#include <ios>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int part1(const string &program) {
    int total_jumps = 0;

    unordered_map<char, int> value = {
        {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
    };

    char prev = 'r';

    for (char c : program) {
        if (value[prev] >= value[c]) {
            total_jumps += value[c] - value[prev] + 6;
        } else {
            total_jumps += value[c] - value[prev];
        }
        prev = c;
    }

    return total_jumps;
}

int part2(const string &program) {
    int total_jumps = 0;
    unordered_map<char, int> freq;
    for (char c : program)
        freq[c]++;

    unordered_map<char, int> value = {
        {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
    };

    char chars[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

    char prev = 'r';

    while (!freq.empty()) {
        for (int decrement = 0; decrement < 6; decrement++) {
            int chars_idx = value[prev] - decrement;
            if (chars_idx < 0)
                chars_idx += 6;

            char target = chars[chars_idx];
            if (!freq.count(target))
                continue;

            freq[target]--;
            if (freq[target] == 0)
                freq.erase(target);

            if (value[prev] >= value[target]) {
                total_jumps += value[target] - value[prev] + 6;
            } else {
                total_jumps += value[target] - value[prev];
            }

            prev = target;
            break;
        }
    }

    return total_jumps;
}

int main() {
    ifstream file("input.txt");

    string program;
    getline(file, program);

    cout << "part1: " << part1(program) << '\n';
    cout << "part2: " << part2(program) << '\n';
}
