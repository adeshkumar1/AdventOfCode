#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <deque>

using namespace std;

vector<pair<int, int>> get_robots(vector<vector<char>>& grid) {
    vector<pair<int, int>> robots;

    for (int r = 0; r < grid.size(); ++r) {
        for (int c = 0; c < grid[r].size(); ++c) {
            if (grid[r][c] == '@') {
                robots.emplace_back(r, c);
            }
        }
    }

    return robots;
}


long long calc_path(vector<vector<char>> &grid) {
    int ROWS = grid.size(), COLS = grid[0].size();
    auto robots = get_robots(grid);

    // vector<vector<bool>> visited(ROWS, vector<bool>(COLS));
    vector<vector<int>> dist(ROWS, vector<int>(COLS, -1));
    

    int dirs[4][2] = {{0, 1}, {1, 0}, {-1, 0}, {0, -1}};

    long long sum = 0;

    for (auto& [r_row, r_col] : robots) {
        deque<pair<int, int>> bfs;
        bfs.emplace_back(r_row, r_col);

        // visited[r_row][r_col] = true;
        dist[r_row][r_col] = 0;

        while (!bfs.empty()) {
            auto [row, col] = bfs.front();
            bfs.pop_front();

            if (grid[row][col] == 'S') {
                sum += dist[row][col];
                break;
            }

            for (auto& [dr, dc] : dirs) {
                int new_row = dr + row, new_col = dc + col;
                if (new_row < 0 || new_row >= ROWS || new_col < 0 || new_col >= COLS || dist[new_row][new_col] != -1 || grid[new_row][new_col] == '#') {
                    continue;
                }
                dist[new_row][new_col] = dist[row][col] + 1;
                bfs.emplace_back(new_row, new_col);
            }
        }

    }

    return sum; 
}

long long part1(vector<vector<vector<char>>> &grids) {
    long long res = 1;
    for (auto& grid : grids) {
        res *= calc_path(grid);
    }
    return res;
}

int main() {
    ifstream file("input.txt");
    string line;

    vector<vector<vector<char>>> grids;

    vector<vector<char>> curr;

    while (getline(file, line)) {
        if (line.empty()) {
            grids.push_back(curr);
            curr.clear();
        } else {
            curr.push_back(vector<char>(line.begin(), line.end()));
        }
    }

    grids.push_back(curr);

    long long res = part1(grids);
    cout << "part1: " << res << '\n';
    return 0;
}