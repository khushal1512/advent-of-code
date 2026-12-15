#include <bits/stdc++.h>
using namespace std;

int price(const string &s) {
  int n = (int)s.size();
  for (int period = 1; period <= n; period++) {
    vector<char> slot(period, '?');
    bool ok = true;

    for (int i = 0; i < n; i++) {
      char ch = s[i];
      if (ch == '?')
        continue;

      int idx = i % period;
      if (slot[idx] == '?') {
        slot[idx] = ch;
      } else if (slot[idx] != ch) {
        ok = false;
        break;
      }
    }

    if (ok)
      return period;
  }
  return n;
}

int main() {
  ifstream file("input.txt");

  string combined;
  string line;
  while (getline(file, line)) {
    if (!line.empty() && line.back() == '\r')
      line.pop_back();
    if (!line.empty())
      combined += line;
  }

  long long part2 = price(combined);
  cout << part2 << "\n";
  return 0;
}
