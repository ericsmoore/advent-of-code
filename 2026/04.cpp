#include <iostream>
#include <string>

using namespace std;

bool patternsMatch(const string& substr, string& pattern) {
    for(int i = 0; i < substr.length(); ++i) {
        if(pattern.at(i) == '?') {
            pattern[i] = substr.at(i);
            continue;
        }
        
        if (pattern.at(i) != substr.at(i) && substr.at(i) != '?')
            return false;
    }
    return true;
}

// not great to make so many substrings, should use `%`
bool periodWorks(int period, const string& code) {
    string pattern = code.substr(0, period);
    for(int i = period; i < code.length(); i += period) {
        if (patternsMatch(code.substr(i, period), pattern)) continue;
        return false;
    }
    return true;
}

int solveBarcode(const string& code) {
    for (int period = 1; period < code.length(); ++period) {
        if (periodWorks(period, code)) return period;
    }
    return code.length();
}

int main() {
    int instructions = 0;
    string longBarcode = "";
    for (string code; getline(cin, code);) {
        longBarcode += code;
        instructions += solveBarcode(code);
    }
    cout << instructions << endl;
    cout << solveBarcode(longBarcode) << endl;
}
