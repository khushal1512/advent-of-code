#include<bits/stdc++.h>
using namespace std;

int color_index(char c) {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default:  return -1;
    }
}

int main() {
    ifstream file("input.txt");

    string program;
    file >> program;

    const int cycle = 6;
    int cnt[cycle] = {0};
    int remaining = 0;

    for (char c : program) {
        int idx = color_index(c);
        if (idx != -1) {
            cnt[idx]++;
            remaining++;
        }
    }

    int curr = 0;       // robot starts at 'r' (index 0)
    long long total = 0;

    // At each step, pick the available color that gives the largest distance d (6 down to 1)
    while (remaining > 0) {
        for (int d = cycle; d >= 1; d--) {
            int target = (curr + d) % cycle;
            if (cnt[target] > 0) {
                cnt[target]--;
                remaining--;
                total += d;
                curr = target;
                break;
            }
        }
    }

    cout << total << "\n";
    return 0;
}