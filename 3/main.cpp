#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int part1(vector<vector<char>> &grid) {
    int ROWS = grid.size(), COLS = grid[0].size();
    int squares = 0;

    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            if (grid[row][col] != '#') {
                continue;
            }

            for (int side_len = 1; side_len < min(ROWS - row, COLS - col);
                 ++side_len) {
                if (grid[row + side_len][col] == '#' &&
                    grid[row][col + side_len] == '#' &&
                    grid[row + side_len][col + side_len] == '#') {
                    squares++;
                }
            }
        }
    }
    return squares;
}

int part2(vector<vector<char>> &grid) {
    int ROWS = grid.size(), COLS = grid[0].size();
    int squares = 0;

    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            for (int side_len = 2; side_len < min(ROWS - row, COLS - col);
                 ++side_len) {
                for (int rot = 1; rot < side_len; ++rot) {
                    if (grid[row][col + rot] == '#' &&
                        grid[row + rot][col + side_len] == '#' &&
                        grid[row + side_len - rot][col] == '#' &&
                        grid[row + side_len][col + side_len - rot] == '#') {
                        squares++;
                    }
                }
            }
        }
    }

    return squares + part1(grid);
}

int main() {
    ifstream file("input.txt");
    vector<vector<char>> grid;

    string line;
    while (getline(file, line)) {
        grid.push_back(vector<char>(line.begin(), line.end()));
    }

    cout << "part1: " << part1(grid) << '\n';
    cout << "part2: " << part2(grid) << '\n';
}
