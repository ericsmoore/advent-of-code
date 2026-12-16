#include <string>
#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

void solve(string seed, long long startIdx, int passLen) {
    int seedLen = seed.length();
    string pass(passLen, '\0');

    for(int i = 0; i < passLen; ++i) {
        long curIdx = startIdx - 1 + i;

        while(curIdx > seedLen - 1) {
            long curStep = sqrt(2 * (curIdx - seedLen + 0.25)) - 0.5;
            long chunkStartIdx = seedLen + (curStep * (curStep + 1)) / 2;
            long chunkIdx = curIdx - chunkStartIdx;

            curIdx = (curStep) * 2 - chunkIdx;
        }

        pass[i] = seed[curIdx];
    }

    cout << pass << endl;
}

int main() {
    string seed = "vgbkdrqc";
    int start = 1279;
    int length = 16;

    solve(seed, start, length);
    solve(seed, start + 100000000000000, length);
}

// // naive solution for part one
// void partOne(string seed, int start, int length) {
//     for(int i = 1; seed.length() < start + length; ++i) {
//         string substring = seed.substr(i - 1, i);
//         reverse(substring.begin(), substring.end());
//         seed += substring;
//     }
//     cout << seed.substr(start - 1, length) << endl;
// }
