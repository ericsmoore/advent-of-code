#include <iostream>
#include <string>
#include <vector>
#include <utility>

using namespace std;

pair<int, int> countSquaresAt(vector<string>& grid, int i, int j) {
    int count = 0;
    int rotatedCount = 0;
    for(int w = 1; j + w < grid.at(i).length() && i + w < grid.size(); ++w) {
        if(grid[i][j] == '#' && grid[i+w][j+w] == '#' 
        && grid[i][j+w] == '#' && grid[i+w][j] == '#')
            count++;
        for(int o = 1; o < w; ++o) {
            if(grid[i][j+o] == '#' && grid[i+o][j+w] == '#' 
            && grid[i+w][j+w-o] == '#' && grid[i+w-o][j] == '#')
                rotatedCount++;
        }
    }
    return make_pair(count, rotatedCount);
}

int main() {
    vector<string> grid;
    for (string line; getline(cin, line);) {
        grid.push_back(line);
    }

    pair<int, int> squares(0,0);
    for(int i = 0; i < grid.size(); ++i) {
        for(int j = 0; j < grid[i].length(); ++j) {
            pair<int, int> counted = countSquaresAt(grid, i, j);
            squares.first += counted.first;
            squares.second += counted.second;
        }
    }

    cout << squares.first << endl;
    cout << squares.second + squares.first << endl;
}
