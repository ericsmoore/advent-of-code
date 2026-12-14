#include <iostream>
#include <utility>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_set>

using namespace std;

enum op {APP, MUL, DIV, REP, OCT, BKS};
vector<tuple<int,int, int>> buttons;

int toOct(int value) {
    ostringstream ss;
    ss << oct << value;
    return stoi(ss.str());
}

int replace(int value, int og, int nw) {
    string valueStr = to_string(value);
    for(int i = 0; i < valueStr.length(); ++i) {
        if(valueStr.at(i) == og + '0') valueStr[i] = nw + '0';
    }
    return stoi(valueStr);
}

// i don't really know, very fragile, very bad
tuple<int,int,int> parseToken(const string& token) {
    if(token.contains("bksp")) return make_tuple(op::BKS, 0, 0);
    if(token.contains("oct")) return make_tuple(op::OCT, 0, 0);
    if(token.contains('-')) return make_tuple(op::REP, token.at(1) - '0', token.at(4) - '0');
    if(token.contains('/')) return make_tuple(op::DIV, token.at(2) - '0', 0);
    if(token.contains('*')) return make_tuple(op::MUL, token.at(2) - '0', 0);
    return make_tuple(op::APP, token.at(1) - '0', 0);
}

int evalButton(tuple<int, int, int> button, int value) {
    auto[o, a, b] = button;
    switch(o) {
    case op::APP:
        return value * 10 + a;
    case op::MUL:
        return value * a;
    case op::DIV:
        return value / a;
    case op::REP:
        return replace(value, a, b);
    case op::OCT:
        return toOct(value);
    case op::BKS:
        return value / 10;
    }
    return -1;
}

void parseInput() {
    string input = "REDACTED, see <https://adventofcode.com/2026>";
    stringstream ss(input);
    string token;
    while(getline(ss, token, ' ')) {
        buttons.push_back(parseToken(token));
    }
}

void solve() {
    unordered_set<int> nums;

    int numButtons = buttons.size();
    for(int i = 0; i < numButtons; ++i) {
        int v1 = evalButton(buttons.at(i), 0);
        for(int j = 0; j < numButtons; ++j) {
            int v2 = evalButton(buttons.at(j), v1);
            for(int k = 0; k < numButtons; ++k) {
                nums.insert(evalButton(buttons.at(k), v2));
            }
        }
    }

    int sum = 0;
    for(int num : nums) {
        sum += num;
    }
    cout << sum << endl;
}

void solve2() {
    unordered_set<int> nums;
    int numButtons = buttons.size();
    vector<int> activeValues = {0};

    while (activeValues.size() != 0) {
        int value = activeValues.back();
        nums.insert(value);
        activeValues.pop_back();

        for(int i = 0; i < numButtons; ++i) {
            int v = evalButton(buttons.at(i), value);
            if(v > 9999) continue;
            bool inserted = nums.insert(v).second;
            if(inserted) activeValues.push_back(v);
        }
    }

    int sum = 0;
    for(int num : nums) {
        sum += num;
    }
    cout << sum << endl;
}


int main() {
    parseInput();
    solve();
    solve2();
}
