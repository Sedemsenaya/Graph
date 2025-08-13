//
// Created by Colli on 9/30/2024.
//

#ifndef CS415_PROJECT_1_MODIFIED_VERTEX_HPP
#define CS415_PROJECT_1_MODIFIED_VERTEX_HPP


#include <iostream>
#include <vector>
#include <string>

class Vertex {
public:
    std::string word; // The word represented by this vertex
    bool activePath;  // Flag to indicate if the vertex is on an active path

    Vertex(const std::string &w) : word(w), activePath(false) {}
};


#endif //CS415_PROJECT_1_MODIFIED_VERTEX_HPP
