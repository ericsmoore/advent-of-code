#include <iostream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <utility>

using namespace std;

void buildInstructions(unordered_map<string, string>& instructions) {
    string line;
    stringstream ss;
    while(getline(cin, line)) {
        ss.str("");
        ss.clear();
        ss << line;

        string _, location, instruction;
        getline(ss, location, ' ');
        getline(ss, _, ' ');
        getline(ss, instruction, '\n');
        instructions[location] = instruction;
    }
}

pair<int, int> locate(string location, unordered_map<string, string>& instructions) {
    string instruction = instructions[location];
    stringstream ss(instruction);

    string instructionType;
    getline(ss, instructionType, ' ');

    if(instructionType == "at") {
        string x, y;
        getline(ss, x, ',');
        getline(ss, y, ' ');

        return make_pair(stoi(x), stoi(y));
    }
    if(instructionType == "between") {
        string _, locA, locB;
        getline(ss, locA, ' ');
        getline(ss, _, ' ');
        getline(ss, locB, ' ');
        pair<int, int> coordA = locate(locA, instructions);
        pair<int, int> coordB = locate(locB, instructions);
        int x = (coordA.first + coordB.first) / 2;
        int y = (coordA.second + coordB.second) / 2;
        return make_pair(x, y);
    }
    else {
        string _, loc;
        ss >> _ >> loc;
        ss.clear();
        ss.str(instructionType);
        string dx, dy;
        getline(ss, dx, ',');
        getline(ss, dy, ' ');
        pair<int, int> coords = locate(loc, instructions);
        int x = coords.first + stoi(dx);
        int y = coords.second + stoi(dy);
        return make_pair(x, y);
    }
}

int main() {
    unordered_map<string,string> instructions;
    buildInstructions(instructions);
    pair<int, int> coords = locate("SHOVEL", instructions);
    cout << coords.first << "," << coords.second << endl;
    // giving up on part 2. I don't want to solve equations
}
