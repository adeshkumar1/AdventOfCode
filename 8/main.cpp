#include <algorithm>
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

string part1(string &seed, long password_start, int password_length) {
    string extended = seed;

    int idx = 0;
    while (extended.size() < password_start + password_length) {
        string substr = extended.substr(idx, idx + 1);
        reverse(substr.begin(), substr.end());
        extended += substr;
        idx++;
    }

    return extended.substr(password_start - 1, password_length);
}

int main() {
    ifstream file("input.txt");

    string line;
    vector<vector<string>> input;

    for (int i = 0; i < 3; ++i) {
        getline(file, line);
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

    string seed = input[0].back();
    long password_start = stoi(input[1].back()) + 100000000000000;
    int password_length = stoi(input[2].back());

    string password = part1(seed, password_start, password_length);
    cout << "part1: " << password << '\n';
}
