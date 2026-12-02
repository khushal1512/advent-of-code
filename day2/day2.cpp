#include <bits/stdc++.h>
using namespace std;

int index(char c) {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2; 
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: return -1;
    }
}

int main() {
    // the question is kind of confusing to understand at first TT
    ifstream file("input.txt");

    // we are given a program and we have to move to the next letter in that seq
    // from the infinite series of 'roygbv` until the program is over and we 
    // have to count the total steps it took
    string program; 
    file >> program;

    const int cycle = 6; // "roygbv".size()
    int curr = 0;
    long long total = 0;

    for(char c : program) {
        int target = index(c);
        if(target == -1) continue;

        // Example: program = "oobvb" (start at 'r' = 0)
        // 'o' (0 -> 1): 1 step
        // 'o' (1 -> 1, wraps full loop): 6 steps
        // 'b' (1 -> 4): 3 steps
        // 'v' (4 -> 5): 1 step
        // 'b' (5 -> 4, wraps past 'v' to 'b'): 5 steps
        // "+ cycle) % cycle" wraps negative differences into 0..5; 0 means a loop of 6.
        int steps = (target - curr + cycle) % cycle;
        if(steps == 0) steps = cycle;

        total += steps;
        curr = target;
    }
    
    cout << total << "\n";
    return 0;
}