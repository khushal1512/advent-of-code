#include <bits/stdc++.h>
using namespace std;

int main() {
  ifstream file("input.txt");

  vector<string> grid;
  string line;
  while (getline(file, line)) {
    if (!line.empty() && line.back() == '\r')
      line.pop_back();

    if (!line.empty())
      grid.push_back(line);
  }

  if (grid.empty()) {
    cout << 0 << "\n";
    return 0;
  }

  int r = grid.size();
  int c = grid[0].size();
  long long ans = 0;

  // collect coordinates of all '#' trees so we can check any two points as a side
  // of a square (including rotated/diagonal squares)
  vector<pair<int, int>> trees;
  for (int row = 0; row < r; row++) {
    for (int col = 0; col < c; col++) {
      if (grid[row][col] == '#')
        trees.push_back({row, col});
    }
  }

  // try every ordered pair of distinct trees (i, j) as two adjacent corners
  // and rotate (dr, dc) by 90 degrees to find the other two corners
  long long matches = 0;
  int n = trees.size();
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (i == j)
        continue;

      int dr = trees[j].first - trees[i].first;
      int dc = trees[j].second - trees[i].second;

      pair<int, int> perps[2] = {{-dc, dr}, {dc, -dr}};
      for (auto [pr, pc] : perps) {
        int r3 = trees[i].first + pr;
        int c3 = trees[i].second + pc;
        int r4 = trees[j].first + pr;
        int c4 = trees[j].second + pc;

        if (r3 >= 0 && r3 < r && c3 >= 0 && c3 < c && grid[r3][c3] == '#' &&
            r4 >= 0 && r4 < r && c4 >= 0 && c4 < c && grid[r4][c4] == '#') {
          matches++;
        }
      }
    }
  }

  // each square has 4 directed edges and 2 perpendicular directions (4 * 2 = 8),
  // so divide total matches by 8 to get the actual square count
  ans = matches / 8;
  cout << ans << "\n";
  return 0;
}