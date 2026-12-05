#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

int apply_button(const string &button, int prev) {
    size_t idx = button.find("->");

    if (button == "bksp") {
        return prev / 10;
    } else if (button == "oct") {
        stringstream ss;
        ss << std::oct << prev;
        return stoi(ss.str());
    } else if (button[0] == '*') {
        return prev * stoi(button.substr(1));
    } else if (button[0] == '/') {
        return prev / stoi(button.substr(1));
    } else if (idx != string::npos) {
        char A = button[0], B = button[3];
        string prev_str = to_string(prev);
        replace(prev_str.begin(), prev_str.end(), A, B);
        return stoi(prev_str);
    } else {
        if (prev == 0) {
            return stoi(button);
        }
        string prev_str = to_string(prev);
        prev_str += button;
        return stoi(prev_str);
    }
}

int part1(vector<string> &buttons) {
    unordered_set<int> reached_nums;

    function<void(int, int)> backtrack = [&](int count, int val) {
        if (count == 3) {
            reached_nums.insert(val);
            return;
        }

        for (const auto &button : buttons) {
            backtrack(count + 1, apply_button(button, val));
        }
    };
    backtrack(0, 0);

    return accumulate(reached_nums.begin(), reached_nums.end(), 0);
}

int part2(vector<string> &buttons) {
    unordered_set<int> reached_nums;

    function<void(int)> backtrack = [&](int val) {
        if (to_string(val).size() > 4 || reached_nums.count(val) > 0) {
            return;
        }

        reached_nums.insert(val);

        for (const auto &button : buttons) {
            backtrack(apply_button(button, val));
        }
    };
    backtrack(0);

    return accumulate(reached_nums.begin(), reached_nums.end(), 0);
}

int main() {
    ifstream file("input.txt");

    string line;
    getline(file, line);

    vector<string> buttons;

    string curr = "";
    for (char c : line) {
        if (c == '[' || c == ' ')
            continue;

        if (c == ']') {
            buttons.push_back(curr);
            curr.clear();
        } else {
            curr += c;
        }
    }

    cout << "part1: " << part1(buttons) << '\n';
    cout << "part2: " << part2(buttons) << '\n';
}
