//
// Created by Ali A. Kooshesh on 2020-01-20, modified on 2020-09-15
//
#include "NeighborGraph.hpp"
#include "Graph.hpp"
#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<tuple>

using namespace std;

void readStartTargetWords(const std::string &inputFileName, std::vector<std::tuple<std::string, std::string>> &startTargetVector ) {
    std::ifstream pairStream;
    pairStream.open(inputFileName, std::ios_base::in);
    if( ! pairStream.is_open()) {
        std::cout << "Unable to open the input file ->" << inputFileName << "<- that contains pairs of words.\n";
        exit(2);
    }
    std::cout << "Successfully opened " << inputFileName << std::endl;

    std::string start, target;
    while( pairStream >> start && pairStream >> target ) {
        startTargetVector.push_back(std::make_tuple(start, target));
    }
}


void readWords(std::fstream &inStream, std::vector<std::string> & words) {
    // inStream is an open stream. This function reads a series of words
    // from the stream and stores them in "words".

    std::string word;
    while( inStream >> word )
        words.push_back(word);
}


int main(int argc, char *argv[]) { // the main function.
    if( argc != 3 ) {
        std::cout << "usage: " << argv[0] << " inputFileNameThatContainsDictionary inputFileNameThatContainsPairsOfWords\n";
        exit(1);
    }

    std::fstream wordStream;
    wordStream.open(argv[1], std::ios_base::in);
    if( ! wordStream.is_open()) {
        std::cout << "Unable to open input file ->" << argv[1] << "<-\n";
        exit(2);
    }
    std::cout << "Successfully opened " << argv[1] << std::endl;

    std::vector<std::string> dictionary;
    readWords(wordStream, dictionary);
//    for( auto word: dictionary )
//        std::cout << word << std::endl;


////    #TODO: made update here
    NeighborGraph neighborGraph(dictionary);



////    cout << neighborGraph.numConnectedComponents();
////    cout << neighborGraph.sizeOfConnectedComponent(4);
////    cout << neighborGraph.ladderExists("kate", "fate");
    vector<std::string> ladder;

////    neighborGraph.bfsPathFromTo("lake", "bate", ladder);
////    neighborGraph.bfsPathFromTo("lake", "bate", ladder);
////    cout << neighborGraph.bfsPathFromToShortestLengthCount("lake", "bate", ladder)<<endl;
////    cout << neighborGraph.longestShortestLadder()<<endl;
//
////    for(auto i: ladder) {
////        cout << i << endl;
////    }
////    neighborGraph.dfsPathFromTo("cell", "fate", ladder);
//
////    for( auto i : dictionary) {
////        cout << neighborGraph.neighborsOf(i) << endl;
////    }
//
    std::vector<std::tuple<std::string, std::string>> startTargetVector;
    readStartTargetWords( argv[2], startTargetVector );
    for( auto [start, target]: startTargetVector ) {
        std::cout << start << " " << target << std::endl;
        neighborGraph.dfsPathFromTo(start, target, ladder);
        cout << "Shortest bfs number of ladders between " <<start << " and " << target << " is: "<< neighborGraph.bfsPathFromTo(start, target, ladder) <<endl;
    }

    int totalComponents = neighborGraph.numConnectedComponents();
    std::cout << "Total components: " << totalComponents << std::endl;

    for (int i = 1; i <= totalComponents; ++i) {
        std::cout << "Size of component " << i << ": " << neighborGraph.sizeOfConnectedComponent(i) << std::endl;
    }
    cout << "The size : " << neighborGraph.size() << endl;
//    cout << "Does Ladder exist between fake and bate : " << neighborGraph.ladderExists("fake", "bate") << endl;
//    cout << "Does Ladder exist between cell and fate : " << neighborGraph.ladderExists("cell", "fate") << endl;
    cout << "Length of the longest shortest ladder : " << neighborGraph.longestShortestLadder() << endl;


    return 0;
}
