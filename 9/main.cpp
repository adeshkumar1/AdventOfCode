#include <array>
#include <fstream>
#include <iostream>
#include <unordered_map>

using namespace std;

long long print_time(vector<vector<char>> &grid) {
    unordered_map<char, long long> base_cost = {
        {'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13},

    };

    long long result = 0;
    for (int r = 0; r < grid.size(); ++r) {
        for (int c = 0; c < grid[r].size(); ++c) {
            if (!base_cost.count(grid[r][c]))
                continue;

            long long position_factor = 1 + r + 1000 * c;
            result += position_factor * base_cost[grid[r][c]];
        }
    }

    return result;
}

int fill_in(vector<vector<char>> &grid, array<array<int, 2>, 4> neighbors,
            int row, int col) {
    array<int, 2> empty = {-1, -1};

    auto [right, left, bottom, top] = neighbors;

    auto [right_char, left_char, bottom_char, top_char] = array{
        right != empty ? grid[right[0]][right[1]] : '?',
        left != empty ? grid[left[0]][left[1]] : '?',
        bottom != empty ? grid[bottom[0]][bottom[1]] : '?',
        top != empty ? grid[top[0]][top[1]] : '?',
    };

    string connects_below = ".|F&";
    string connects_above = ".|LJ";
    string connects_left = ".-7J";
    string connects_right = ".-FL";

    int count = 0;

    if (connects_below.find(top_char) != string::npos &&
        connects_above.find(bottom_char) != string::npos) {
        count++;
        grid[row][col] = '|';
    }
    if (connects_right.find(left_char) != string::npos &&
        connects_left.find(right_char) != string::npos) {
        count++;
        grid[row][col] = '-';
    }
    if (connects_left.find(right_char) != string::npos &&
        connects_above.find(bottom_char) != string::npos) {
        count++;
        grid[row][col] = 'F';
    }
    if (connects_right.find(left_char) != string::npos &&
        connects_above.find(bottom_char) != string::npos) {
        count++;
        grid[row][col] = '7';
    }
    if (connects_below.find(top_char) != string::npos &&
        connects_left.find(right_char) != string::npos) {
        count++;
        grid[row][col] = 'L';
    }

    if (connects_below.find(top_char) != string::npos &&
        connects_right.find(left_char) != string::npos) {
        count++;
        grid[row][col] = 'J';
    }

    if (count != 1)
        grid[row][col] = '.';

    cout << "count: " << count << endl;

    return grid[row][col] != '.';
}

long long part1(vector<vector<char>> &grid) {
    array<array<int, 2>, 4> dir = {{{0, 1}, {0, -1}, {1, 0}, {-1, 0}}};
    int dot_count = 0;
    while (true) {
        int filled = 0;

        for (int r = 0; r < grid.size(); ++r) {
            for (int c = 0; c < grid[r].size(); ++c) {
                int count = 0;

                array<array<int, 2>, 4> neighbors = {
                    {{-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}}};

                if (grid[r][c] == '.') {
                    for (int i = 0; i < 4; ++i) {
                        auto [dr, dc] = dir[i];
                        int row = dr + r, col = dc + c;
                        if (row < 0 || row >= grid.size() || col < 0 ||
                            col >= grid[0].size() || grid[row][col] == '#')
                            continue;

                        neighbors[i][0] = row;
                        neighbors[i][1] = col;

                        count++;
                    }
                }

                if (count >= 2) {
                    printf("(%d, %d)\n", r, c);
                    // cout << "filled: " << filled << '\n';
                    filled += fill_in(grid, neighbors, r, c);
                    // cout << "filled: " << filled << '\n';
                }
            }
        }

        if (filled == 0)
            break;
    }
    return print_time(grid);
}

int main() {
    ifstream file("test.txt");
    string line;

    vector<vector<char>> grid;

    while (getline(file, line)) {
        grid.push_back(vector<char>(line.begin(), line.end()));
    }

    long long ans = part1(grid);
    cout << '\n';
    for (auto &vec : grid) {
        string row(vec.begin(), vec.end());
        cout << row << endl;
    }
    cout << '\n';
    cout << "part1: " << ans << endl;
}
