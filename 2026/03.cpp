#include <iostream>
#include <string>
#include <vector>

using namespace std;

int countSquaresAt(vector<string>& grid, int i, int j) {
    if (grid[i][j] != '#') return 0;
    int count = 0;
    for(int w = 1; j + w < grid.at(i).length() && i + w < grid.size(); ++w) {
        if(grid[i+w][j+w] == '#' && grid[i][j+w] == '#' && grid[i+w][j] == '#')
            count++;
    }
    return count;
}


// int countRotatedSquaresAt(vector<string>& grid, int i, int j) {
//     if (grid[i][j] != '#') return 0;
//     int count = 0;
//     for(int w = 1; j + w < grid.at(i).length() && i + w < grid.size(); ++w) {
//         if(grid[i+w][j+w] == '#' && grid[i][j+w] == '#' && grid[i+w][j] == '#')
//             count++;
//     }
//     return count;
// }

int main() {
    vector<string> grid;
    for (string line; getline(cin, line);) {
        grid.push_back(line);
    }

    int squares = 0;
    // int rotatedSquares = 0;
    for(int i = 0; i < grid.size(); ++i) {
        for(int j = 0; j < grid[i].length(); ++j) {
            squares += countSquaresAt(grid, i, j);
            // rotatedSquares += countRotatedSquaresAt(grid, i, j);
        }
    }

    cout << squares << endl;
    // cout << rotatedSquares << endl;
}
