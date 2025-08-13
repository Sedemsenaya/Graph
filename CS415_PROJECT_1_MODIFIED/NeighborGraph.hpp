//
// Created by Colli on 9/30/2024.
//

#ifndef CS415_PROJECT_1_MODIFIED_NEIGHBORGRAPH_HPP
#define CS415_PROJECT_1_MODIFIED_NEIGHBORGRAPH_HPP


#include <iostream>
#include <vector>
#include <stack>
#include "Graph.hpp"

using namespace std;

class NeighborGraph {

public:
    NeighborGraph(const std::vector<std::string> &words);
    int numConnectedComponents();
    int sizeOfConnectedComponent(int i);
    int size();
    bool ladderExists(const std::string &startWord, const std::string &targetWord);
    void dfsPathFromTo(const std::string &startWord, const std::string &targetWord, std::vector<std::string> &ladder);
    int bfsPathFromTo(const std::string &startWord, const std::string &targetWord, std::vector<std::string> &ladder);
    std::vector<std::string> neighborsOf(std::string someWord);
    std::vector<std::string> pathFromTo(std::string from, std::string to);
    int longestShortestLadder();
    int bfsPathFromToShortestLengthCount(const std::string &startWord, const std::string &targetWord, std::vector<std::string> &ladder);

    void calculateConnectedComponents();
    void dfsConnectedComponent(int idx, int &componentSize);

private:
    Graph g;
    std::string startWord, targetWord;
    void resetPath();
    std::vector<int> componentSizes;      // Store sizes of connected components
};


#endif //CS415_PROJECT_1_MODIFIED_NEIGHBORGRAPH_HPP
