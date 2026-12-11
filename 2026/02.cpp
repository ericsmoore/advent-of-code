#include <iostream>
#include <unordered_map>

using namespace std;

string input;

int partOne() {
    unordered_map<char, int> distanceTo = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };
    int dist = 0;
    int offset = 0;
    for (char col : input) {
        int distance = (distanceTo[col] - offset + 6) % 6;
        offset = distanceTo[col];
        distance = distance != 0 ? distance : 6;
        dist += distance;
    }
    return dist;
}

int partTwo() {
    int dist = 0;
    unordered_map<char, int> numCol = {
        {'r', 0},
        {'o', 0},
        {'y', 0},
        {'g', 0},
        {'b', 0},
        {'v', 0}
    };
    for (char col : input) {
        numCol.at(col)++;
    }

    dist += numCol['r'] * 6;
    int nextDist = 5;
    for(char c : string("vbgyo")) {
        if (numCol[c]) {
            dist += nextDist;
            for (int i = 0; i < numCol[c] - 1; ++i) {
                dist += 6;
            }
        } else nextDist--;
    }
    return dist;
}

int main() {
  cin >> input;
  cout << partOne() << endl;
  cout << partTwo() << endl;
}
