#include <bits/stdc++.h>
using namespace std;

int main() {
  // we have the input in a txt file, so we gonna read from there using this
  // file stream
  ifstream file("input.txt");

  // element : count
  unordered_map<long long, int> freq;

  long long id;
  // took me some googling but it's not right shift, it is the extraction
  // operator we are extracting the elements from the txt file, it reads
  // whitespace separated integer and stores in id just like "cin >>
  // variable_to_hold_val"
  while (file >> id) {
    freq[id]++;
  }

  // now we move (element : count) into pairs and into vectors so we sort them
  // we have the following mapping
  /*
   * element -> pair.first
   * count -> pair.second
   */
  vector<pair<long long, int>> v(freq.begin(), freq.end());

  // sort the vector in desc order and take out the three highest freq elements
  sort(v.begin(), v.end(), [](const auto &a, const auto &b) {
    return a.second < b.second;
    // we are sorting based on the frequency here in this lambda func
    /*
     * for part 1 req output is dictated by most freq
     * now we want least freq so the only change here is `a.second < b.second`
     */
  });

  long long answer = v[0].first * v[1].first * v[2].first;
  cout << answer << "\n";
  return 0;
}
