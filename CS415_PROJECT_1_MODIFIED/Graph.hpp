//
// Created by Colli on 9/30/2024.
//

#ifndef CS415_PROJECT_1_MODIFIED_GRAPH_HPP
#define CS415_PROJECT_1_MODIFIED_GRAPH_HPP
#include <iostream>
#include <vector>
#include "Vertex.hpp"

class Graph {
private:
    std::vector<Vertex> vertices;  // Vector to store vertices
    std::vector<std::vector<int>> adjList;  // Adjacency list

public:
    // Add a vertex to the graph
    void addVertex(const std::string &word) {
        vertices.emplace_back(word);
        adjList.emplace_back(); // Create a new list for the new vertex
    }

    // Add an edge between two vertices
    void addEdge(const std::string &word1, const std::string &word2) {
        int index1 = findIndex(word1);
        int index2 = findIndex(word2);
        if (index1 != -1 && index2 != -1) {
            adjList[index1].push_back(index2); // Add index2 to the adjacency list of index1
            adjList[index2].push_back(index1); // Add index1 to the adjacency list of index2 (for undirected graph)
        }
    }

    // Print the adjacency list
    void printAdjList() const {
        for (size_t i = 0; i < vertices.size(); ++i) {
            std::cout << i << ": ";  // Print index
            for (int neighbor : adjList[i]) {
                std::cout << neighbor << " ";  // Print neighbor index
            }
            std::cout << std::endl;
        }
    }

    // Find the index of a word in the vertices vector
    int findIndex(const std::string &word) const {
        for (size_t i = 0; i < vertices.size(); ++i) {
            if (vertices[i].word == word) {
                return i;  // Return the index if found
            }
        }
        return -1; // Return -1 if the word is not found
    }

    int positionalDiff(std::string word1, std::string word2) {
        int diff = 0;
        for(int i = 0; i < word1.size(); i++) {
            if(word1.at(i) != word2.at(i)) {
                diff++;
            }
        }
        return diff;
    }

    // Method to reset activePath for all vertices
    void resetActivePaths() {
        for (auto &vertex : vertices) {
            vertex.activePath = false;  // Reset activePath for each vertex
        }
    }

    int size() const {
        return vertices.size();
    }

    // Getter to access vertices
    std::vector<Vertex>& getVertices() {
        return vertices;
    }

    // Getter to access vertices
    std::vector<std::vector<int>>& getAdjList() {
        return adjList;
    }
};

#endif //CS415_PROJECT_1_MODIFIED_GRAPH_HPP
