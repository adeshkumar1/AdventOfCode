#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int barcode_solve(string &input) {
    for (int substr_size = 1; substr_size < input.size(); ++substr_size) {
        string pattern = input.substr(0, substr_size);
        int pattern_idx = 0;

        bool pattern_passed = true;

        for (char c : input) {
            if (pattern[pattern_idx] == '?') {
                pattern[pattern_idx] = c;
            }

            if (c != '?' && c != pattern[pattern_idx]) {
                pattern_passed = false;
                break;
            }
            pattern_idx = (pattern_idx + 1) % pattern.size();
        }

        if (pattern_passed) {
            return substr_size;
        }
    }

    return input.size();
}

int part1(vector<string> &barcodes) {
    int total = 0;
    for (auto &barcode : barcodes) {
        total += barcode_solve(barcode);
    }
    return total;
}

int main() {
    ifstream file("input.txt");
    string total_barcode = "";
    vector<string> input;
    string line;
    while (getline(file, line)) {
        input.push_back(line);
        total_barcode += line;
    }

    cout << "part1: " << part1(input) << '\n';
    cout << "part2: " << barcode_solve(total_barcode) << '\n';
}
