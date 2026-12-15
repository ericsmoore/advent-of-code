#include <iostream>
#include <string>
#include <sstream>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <deque>

using namespace std;

void fillAdjList(unordered_map<int, unordered_set<int>>& adjList){
    string line;
    stringstream ss;
    while(getline(cin, line)) {
        ss.str("");
        ss.clear();
        ss << line;

        string vtxStr;
        getline(ss, vtxStr, '-');
        int vtx = stoi(vtxStr);

        string adjStr;
        while(getline(ss, adjStr, ',')){
            int adj = stoi(adjStr);
            if(adj == vtx) continue;
            adjList[vtx].insert(adj);
            adjList[adj].insert(vtx);
        }
    }
}

int main() {
    unordered_map<int, unordered_set<int>> adjList;
    fillAdjList(adjList);
    vector<deque<int>> degrees(5);
    for(auto& [vtx, adjs] : adjList)
        degrees[adjs.size()].push_back(vtx);

    while(degrees.at(0).empty()) {
        for(int i = 1; i < degrees.size(); ++i) {
            while(!degrees.at(i).empty()) {
                int vtx = degrees.at(i).back();
                degrees.at(i).pop_back();
                if(adjList[vtx].size() != i) continue;
                for (int utx : adjList[vtx]) {
                    adjList[utx].erase(vtx);
                    degrees.at(adjList[utx].size()).push_front(utx);
                }
            }
        }
    }
    cout << degrees.at(0).at(0);
}
