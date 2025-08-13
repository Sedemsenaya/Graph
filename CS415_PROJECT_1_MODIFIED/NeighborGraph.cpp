//
// Created by Colli on 9/30/2024.
//

#include <queue>
#include <algorithm>
#include <fstream>
#include "NeighborGraph.hpp"
#include "Graph.hpp"

NeighborGraph::NeighborGraph(const vector<std::string> &words) {
    for( auto word: words ) {
        g.addVertex(word);
    }
    for (int i = 0; i < words.size(); i++) {
        for (int j = i + 1; j < words.size(); j++) {
            if (g.positionalDiff(words.at(i), words.at(j)) == 1)
            {
                g.addEdge(words.at(i),words.at(j));
            }
        }
    }
//    g.printAdjList();
}

void NeighborGraph::resetPath() {
    g.resetActivePaths();
}

int NeighborGraph::size() {
    return g.size();
}


std::vector<std::string> NeighborGraph::neighborsOf(std::string someWord) {
    std::vector<std::string> neighbors;
    int wordIdx = g.findIndex(someWord);

    if (wordIdx != -1) {
        for (int neighborIdx : g.getAdjList()[wordIdx]) {
            neighbors.push_back(g.getVertices()[neighborIdx].word);
        }
    }

    return neighbors;
}

bool NeighborGraph::ladderExists(const string &startWord, const string &targetWord) {
    std::vector<std::string> paths = pathFromTo(startWord, targetWord);
    if (paths.size() == 0)
        return false;
    else
        return true;
}

std::vector<std::string> NeighborGraph::pathFromTo(std::string from, std::string to) {

    std::vector<std::string> path;
    queue<int> q;
    vector<int> previous(g.size(), -1);
    int fromIdx = g.findIndex(from);
    int toIdx = g.findIndex(to);

    // If either the start or end word is not in the graph
    if (fromIdx == -1 || toIdx == -1) {
        std::cerr << "Error: One or both words not found in graph!" << std::endl;
        return path;
    }

    g.resetActivePaths();
    q.push(fromIdx);
    g.getVertices()[fromIdx].activePath = true;

    while (!q.empty()) {
        int currentIdx = q.front();
        q.pop();

        if (currentIdx == toIdx) {
            for (int idx = toIdx; idx != -1; idx = previous[idx]) {
                path.push_back(g.getVertices()[idx].word);
            }
            reverse(path.begin(), path.end());
            return path;
        }

        for (int neighborIdx : g.getAdjList()[currentIdx]){
            if (!g.getVertices()[neighborIdx].activePath) {
                g.getVertices()[neighborIdx].activePath = true;
                previous[neighborIdx] = currentIdx;
                q.push(neighborIdx);
            }
        }
    }

    return path;
}

void NeighborGraph::dfsPathFromTo(const string &startWord, const string &targetWord, vector<std::string> &ladder) {
    ofstream outFile;
    string fileName = startWord + "_" + targetWord + "_dfs.txt";
    outFile.open(fileName);
    ladder = pathFromTo(startWord, targetWord);
    outFile << ladder.size() <<endl <<endl;
    if (ladder.size() == 0) {
        outFile << "No ladder for the pair "<< startWord <<" and "<<targetWord << " exists." <<endl;
    }
    for(auto i: ladder) {
        outFile << i << endl;
    }
}




int NeighborGraph::bfsPathFromTo(const string &startWord, const string &targetWord, vector<std::string> &ladder) {
    // Edge case: if startWord and targetWord are the same
    if (startWord == targetWord) {
        ladder.push_back(startWord);
        return 1;
    }

    resetPath();  // Reset activePath flags for all vertices

    // Prepare for BFS
    std::queue<std::vector<std::string>> q;  // Queue to hold paths
    std::vector<bool> visited(g.size(), false);  // Track visited nodes
    int startIndex = g.findIndex(startWord);
    int targetIndex = g.findIndex(targetWord);
    if (startIndex == -1 || targetIndex == -1) {
        return 0;  // If start or target word doesn't exist in the graph
    }

    visited[startIndex] = true;
    q.push({startWord});  // Initialize BFS with the start word

    int minLength = -1;  // Store the length of the shortest ladder
    int numShortestLadders = 0;  // Count the number of shortest ladders

    while (!q.empty()) {
        std::vector<std::string> currentPath = q.front();
        q.pop();

        std::string lastWordInPath = currentPath.back();
        int lastIndex = g.findIndex(lastWordInPath);

        // Stop BFS if the current path exceeds the length of the shortest ladder found
//        if (minLength != -1 && currentPath.size() > minLength) {
//            break;
//        }

        // Get neighbors of the last word in the current path
        std::vector<std::string> neighbors = neighborsOf(lastWordInPath);

        for (const std::string &neighbor : neighbors) {
            int neighborIndex = g.findIndex(neighbor);

            // If the neighbor has not been visited yet
            if (!visited[neighborIndex]) {
                std::vector<std::string> newPath = currentPath;
                newPath.push_back(neighbor);



                // Check if we've reached the target word
                if (neighbor == targetWord) {
                    if (minLength == -1) {
                        minLength = newPath.size();
                        ladder = newPath;  // Store the first shortest ladder
                    }
                    numShortestLadders++;  // Increment count of shortest ladders
                } else {
                    q.push(newPath);  // Continue BFS by adding the new path to the queue
                }
                visited[neighborIndex] = true;
            }
        }
    }

    // If no ladder is found, set the output to indicate that
    if (ladder.empty()) {
        std::ofstream outFile;
        std::string fileName = startWord + "_" + targetWord + "_bfs.txt";
        outFile.open(fileName);
        outFile << "No ladder for the pair " << startWord << " and " << targetWord << " exists." << std::endl;
    } else {
        // Output the results to a file
        std::ofstream outFile;
        std::string fileName = startWord + "_" + targetWord + "_bfs.txt";
        outFile.open(fileName);

        outFile << "Ladder size: " << ladder.size() << std::endl;
        outFile << "Number of shortest ladders: " << numShortestLadders << std::endl << std::endl;

        for (const std::string &word : ladder) {
            outFile << word << std::endl;
        }

        outFile.close();
    }

    return numShortestLadders;
}

int NeighborGraph::bfsPathFromToShortestLengthCount(const string &startWord, const string &targetWord, vector<std::string> &ladder) {
    // Edge case: if startWord and targetWord are the same
    if (startWord == targetWord) {
        ladder.push_back(startWord);
        return 1;
    }

    resetPath();  // Reset activePath flags for all vertices

    // Prepare for BFS
    std::queue<std::vector<std::string>> q;  // Queue to hold paths
    std::vector<bool> visited(g.size(), false);  // Track visited nodes
    int startIndex = g.findIndex(startWord);
    int targetIndex = g.findIndex(targetWord);
    if (startIndex == -1 || targetIndex == -1) {
        return 0;  // If start or target word doesn't exist in the graph
    }

    visited[startIndex] = true;
    q.push({startWord});  // Initialize BFS with the start word

    int minLength = -1;  // Store the length of the shortest ladder
    int numShortestLadders = 0;  // Count the number of shortest ladders

    while (!q.empty()) {
        std::vector<std::string> currentPath = q.front();
        q.pop();

        std::string lastWordInPath = currentPath.back();
        int lastIndex = g.findIndex(lastWordInPath);

        // Stop BFS if the current path exceeds the length of the shortest ladder found
        if (minLength != -1 && currentPath.size() > minLength) {
            break;
        }

        // Get neighbors of the last word in the current path
        std::vector<std::string> neighbors = neighborsOf(lastWordInPath);

        for (const std::string &neighbor : neighbors) {
            int neighborIndex = g.findIndex(neighbor);

            // If the neighbor has not been visited yet
            if (!visited[neighborIndex]) {
                std::vector<std::string> newPath = currentPath;
                newPath.push_back(neighbor);

                visited[neighborIndex] = true;

                // Check if we've reached the target word
                if (neighbor == targetWord) {
                    if (minLength == -1) {
                        minLength = newPath.size();
                        ladder = newPath;  // Store the first shortest ladder
                    }
                    numShortestLadders++;  // Increment count of shortest ladders
                } else {
                    q.push(newPath);  // Continue BFS by adding the new path to the queue
                }
            }
        }
    }

    return ladder.size();
}

int NeighborGraph::longestShortestLadder() {
    int maxLadderLength = 0;
    std::vector<std::string> longestLadder;

    // Iterate over every pair of vertices in the graph
    for (int i = 0; i < g.size(); i++) {
        for (int j = i + 1; j < g.size(); j++) {
            std::vector<std::string> ladder;

            // Get the words at indices i and j
            std::string word1 = g.getVertices()[i].word;
            std::string word2 = g.getVertices()[j].word;

            // Find the shortest ladder between word1 and word2 using BFS
            int ladderLength = bfsPathFromToShortestLengthCount(word1, word2, ladder);

            // If a valid ladder was found and its length is greater than the current maximum, update the max
            if (ladderLength > 0 && ladderLength > maxLadderLength) {
                maxLadderLength = ladderLength;
                longestLadder = ladder; // Store the longest ladder found so far
            }
        }
    }

    // Write the result to a file
    std::ofstream outFile("longestLadder.txt");
    outFile << "Length of the longest shortest ladder: " << maxLadderLength << std::endl << std::endl;

    outFile << "Ladder: " << std::endl;
    for (const std::string &word : longestLadder) {
        outFile << word << std::endl;
    }

    outFile.close();
    return maxLadderLength;
}


// Calculate the size of all connected components
void NeighborGraph::calculateConnectedComponents() {
    resetPath();  // Reset visited vector for all vertices
    componentSizes.clear();           // Clear previous component sizes

    for (size_t i = 0; i < g.size(); ++i) {
        if (!g.getVertices()[i].activePath) {  // If vertex i is not visited, start a new DFS
            int componentSize = 0;
            dfsConnectedComponent(i, componentSize);  // Perform DFS to find the size of the component
            componentSizes.push_back(componentSize);  // Store the size of this component
        }
    }
}

// DFS to explore all vertices in the same connected component
void NeighborGraph::dfsConnectedComponent(int idx, int &componentSize) {
    g.getVertices()[idx].activePath = true;
    componentSize++;  // Increase the component size by 1

    for (int neighborIdx : g.getAdjList()[idx]) {
        if (!g.getVertices()[neighborIdx].activePath) {
            dfsConnectedComponent(neighborIdx, componentSize);  // Recursively visit neighbors
        }
    }
}

// Return the size of the i-th connected component (1-based index)
int NeighborGraph::sizeOfConnectedComponent(int i) {
    if (componentSizes.empty()) {
        calculateConnectedComponents();  // Ensure components are calculated
    }

    if (i >= 1 && i <= componentSizes.size()) {
        return componentSizes[i - 1];  // Return size (1-based index)
    } else {
        std::cerr << "Invalid component index!" << std::endl;
        return -1;
    }
}

// Return the total number of connected components
int NeighborGraph::numConnectedComponents() {
    if (componentSizes.empty()) {
        calculateConnectedComponents();  // Ensure components are calculated
    }
    return componentSizes.size();
}

