Project 1 -- Neighbor Graph
Due Oct 8, 2024 by 11pm Points 100 Submitting a file upload File Types zip
Summary
This project is based on a dictionary of n-letter words. The objective is to construct a graph using these words as nodes, based on a specific relation that will be described later, and perform various operations on the resulting graph. 

The project consists of a written component and a C++ implementation. 

Definitions
As mentioned earlier, the project uses a dictionary of words. Two words are neighbors if they differ by exactly one positional letter. For examples, cold  and cord are neighbors as are hand and band. On the other hand, words find and pine are not neighbors as their letters differ in two position, first and fourth. Observe that the definition of neighbor suggests that the comparable words have to have the same number of letters. In these examples, we have used 4-letter words. But, this relation can be generalized to n letter words. 

Using the neighbor relation, we can use the words of the dictionary to construct a graph in which the vertices are the words and two words are connected (are adjacent) iff they differ in one positional letter. The resulting graph, which we will call neighbor graph, would have one or more connected component. Every pair of words in each connected component is connected via at least one simple path -- a sequence of words in which each pair of consecutive words in the sequence are neighbors. In this context, a simple path that contains two or more words is called a ladder.

In the following figure, we have applied relation neighbor to the words of a small dictionary and have used a graph to show the resulting connected components. 

The Graph Based on the Neighbor Relation

A few notes about the above graph...

A word may have zero or more neighbors. Word slow has no neighbors, fake has three neighbors, and cell has one neighbor.
Relation neighbor partitions the dictionary into several connected components. In the above example, the dictionary has been divided into three connected components.
You can use the graph to determine if there is a ladder (path) between two given words or not. For example, there is a ladder between words ball and cell (ball - bell - cell.) The path starts with ball and ends at cell. On the other hand, there is no path between words bell and made. This is because each of these two words belongs to a different connected component.
As mentioned above, a simple path between two words is called a ladder. Each consecutive pair of words in a ladder differ by exactly one letter. For example, here is a ladder between words made and rate

made
fade
fake
fate
rate
Here is another one between the same pair of words

made
fade
fake
fate
kate
bate
rate
Can you find other ladders between these two words?

Project Requirements
For this assignment, you will write a C++ program that reads a dictionary of words and builds a graph as the internal representation of relation neighbor, applied to the dictionary words. Once the graph is built, you perform the following operations.

Calculate and print the number of connected components in the graph. For each connected component, print the number of words that it contains.
Given two words, determine if there is a ladder between them or not. If there is a ladder between the two words, find a path between the two words, using a depth-first search algorithm and the shortest path, using a the breadth-first search algorithm.
Find the length of the longest of the shortest ladders in the dictionary. The definition of longest ladder has been provided below.
In addition, you would answer the following questions on paper.

What is the time-complexity of the algorithm that builds the neighbor graph?
What is the time-complexity of an algorithm that determines whether or not there is a ladder between two words. This is a yes/no question and as a result, a ladder does not necessarily need to be constructed.
What is the time-complexity of finding a path between two given words? 
What is the time-complexity of finding the shortest ladder between two given words?
What is the time-complexity of finding the longest ladder in the dictionary?
Longest Shortest Ladders in a Dictionary
The longest ladder in the dictionary is a ladder whose length (number of words in the ladder) is the largest among all ladders between all pairs of words in the dictionary, obtained by the application of a breadth-search algorithm. Therefore to find that ladder, you will have to find a ladder between each pair of words, using a breadth-first search algorithm, and among all such ladders, chose one whose length is the longest. 

Data Structures
A graph can either be internally represented by an adjacency matrix or an adjacency list. For this problem, you should use an adjacency list on the assumption that the degree of vertices is far smaller than the number of vertices. 

An adjacency list can be represented by a vector, where each element contains a list of vertices adjacent to that specific element. Here is a C++ definition for an adjacency list.

std::vector< std::vector<someAppropriateDataType> > adjList;
This poses a problem as the indices of vectors (the outer vector) are small integers and the vertex that they represent is a word, a string. One way to resolve this issue is to use an STL map.

std::map< std::string, std::vector<someAppropriateDataType> > adjList;
The problem with this solution is that every time that you need to look up a word, you have to pay the price of finding it in the map, which is usually an 
. For example, using the above graph, when in a search algorithm, you try to visit neighbors of (vertices adjacent to) kate (fate, tate, rate, bate), you will have to plug each one into the map, triggering an 
 operation.

A solution to this problem is to use a map of your own. Store the words in a vector and use a vector of vectors for the adjacency list. Here is a list of the words and on the left of each word, the index of the element in which it is stored. 

 0 fake
 1 lake
 2 tate
 3 kate
 4 cell
 5 ball
 6 bate
 7 made
 8 rate
 9 fade
10 bell
11 fate
12 wall
13 slow
The element with index of 3, Kate, in the adjacency list would contains the following list in a vector.

 3    11,  2, 8, 6
Of course, the elements of this vector are likely to contain other information, such as whether this vertex is on an active path or not. You will have to design a data type (a C++ class) for this purpose.

Here is a more complete example.  The dictionary contains the following words. Just as in the above example, the integers on the left side of the words are not part of the dictionary. 

0 lake
1 fake
2 fate
3 fade
The adjacency list for this dictionary follows. The colon in the listing separates the index of the row and the list of indices that are adjacent to it.

0: 1 
1: 0 2 3
2: 1 3
3: 1 2
Input/Output
The input to your program will consist of two files: the first contains the dictionary, with one word per line, and the second contains several lines, each with a pair of words. For each pair of words (start and target), your program should either print a ladder between them—if one exists—or display a message indicating its absence.

Your program will first read the dictionary words and build a graph based on the "neighbor" relation.

Once the graph is built, your program should output the number of connected components it contains and the number of vertices in each component.

Additionally, the program should find the longest ladder in the graph, and store both its length and the sequence of words (one per line) in an output file named longestLadder.txt, which your program will create.

Finally, for each pair of words in the second input file, if no ladder exists, the program should print a message similar to the following example to the standard output. For instance, if the pair of words is cell and fate:

No ladder for the pair cell and fate exists.
On the other hand, if a ladder between the pair of words exists, the program should create two output files. One file will contain the words of the ladder found using the depth-first search (DFS) algorithm, and the second will contain one of the ladders found using the breadth-first search (BFS) algorithm. The format of these two files is as follows:

Line 1: For the DFS algorithm, print the number of words in the ladder. Since you are finding only one ladder, this line will display the total number of words in the ladder found by DFS. For the BFS algorithm, print two numbers: the number of words in the ladder and the number of ladders of minimum length between the start and target words.
Line 2: Leave this line blank.
Subsequent lines: List the words in the ladder, starting with the start word and ending with the target word.
The names of the output files should combine the start and target words along with the search method used. For example, if you find a ladder between the words "lake" and "bate," the output file names will be:
lake_bate_dfs.txt
lake_bate_bfs.txt
For example, given the dictionary from the first figure in this file and the start and target words, lake and bate, the file lake_bate_dfs.txt should contain the following. There are many valid paths between these two words, and any one of them is acceptable.

7

lake
fake
fate
rate
kate
tate
bate
While lake_bate_bfs.txt would contain:

4 1

lake 
fake
fate
bate
Finally, you should store the longest ladder in a file called longest_ladder.txt. The format of this file is similar to that of dfs output files.

As indicated above, the dictionary file will contain a collection of words, one per line. All words in the dictionary will have the same number of letters. Therefore, after reading the dictionary, you should count the number of letters in the first word and use this value consistently throughout your program. The start-target file will contain several lines, each consisting of one word, followed by a space, and then a second word. The number of letters in each word will match those in the dictionary.

If you are using CLion to develop your application, you should navigate to Run -> Edit Configurations and configure your program to take the names of the two input files as arguments. The first argument should be the name of the file containing the dictionary, and the second should be the name of the input file containing pairs of words, as depicted in the previous example.

Where to start
You should create a class, call it NeighborGraph with the following member function. This is not a complete set. You might have to add more functions.

NeighborGraph(const std::vector<std::string> &words); This is the constructor of the class. It receives a vector of words. Therefore, before you create instances of Graph, you will have to write a function in main that reads the dictionary words and stores them in a vector.
int numConnectedComponents();  Returns the number of connected components of the graph.
int sizeOfConnectedComponent(int i); Given the index (id) of a connected component, this function returns its number of vertices. For example, if function numConnectedComponents() returns 3, as it should be the case for example if input dictionary was the one we used in the figure at the top of this write up, then sizeOfConnectedComponent(1) should return the number of vertices in one of the connected components. A call to sizeOfConnectedComponent(2) should return the number of vertices in another component, and so forth.
int size(); the number of vertices in the graph. This function should return the number of words with which this graph is built.
bool ladderExists(const std::string &startWord, const std::string &targetWord); This function returns true if a ladder between startWord and targetWord exists. Otherwise, it should return false.
void dfsPathFromTo(const std::string &startWord, const std::string &targetWord, std::vector<std::string> &ladder);  Using depth-first search, finds a ladder between startWord and  targetWord and stores the words of the ladder in vector, ladder. Vector ladder, when this function is called, is empty. On return, it will contain the words of the ladder. Of course, if a ladder doesn't exists, the vector will be unchanged.
int bfsPathFromTo(const std::string &startWord, const std::string &targetWord, std::vector<std::string> &ladder); This function finds and stores one of the shortest ladders between the two words if one exists. Just as dfsPathFromTo, the third argument is an empty array when the function is called. On return, the words of the ladder, if one exists, are stored in ladder. This function returns the number of ladders, of minimum length,  that exist between the start and the target words. 
As mentioned above, you will use a vector for the adjacency list. The elements of this vector are vector of a user-defined data type. This datatype, among other things, will have to contain the index of the adjacent vertex, a Boolean variable to indicate whether it is on the active path or not, etc.

What to Submit
You turn in the written component to the lecture. Store your solution in a directory, zip the directory, and upload it. Do not upload single files or zip files. 

How We Test Your Submissions
We will test your solution on Blue. Be sure to test your solution on Blue before submitting it. You risk losing a significant number of points if your solution does not compile or run, even if it works perfectly on your machine.

Suppose the name of the zip file is project1.zip. Here’s how we will unzip and test it:

unzip project1.zip
cd project1
g++ -std=c++20 *.cpp
./a.out dictionary.txt start-target-words.txt
You are encouraged to submit a Makefile with your solution. The above compiler command assumes that all cpp files in the project directory belong to the project.

Input Files
Here is a zip-file that contains Download Here is a zip-file that containstwo dictionaries, one small and one larger, and the start-target files that go with them.

Here is a more comprehensive zip-file Download Here is a more comprehensive zip-filethat contains the following.

A small dictionary (4 letters) and a start-target file to goes with it.
A larger dictionary (4 letter) and a start-target file that goes with it.
A dictionary that contains 3996 words (4 letters) and a start-target file that goes with it. There is also an output file for the start-target pairs, using a depth-first search algorithm. The format of this output file is not consistent with the specifications of this project.
A dictionary that contains 10119 5-letter words and a start-target file that goes with it. There is also an output file for the start-target pairs, using a depth-first search algorithm. The format of this output file is not consistent with the specifications of this project.
Here is a file that contains  3996 4-letter words Download Here is a file that contains  3996 4-letter words. Once your program runs with the smaller dictionaries, you should try this dictionary. Any of the files that contains start-target words in the zip file should work with this dictionary.

Here is a file that contains 10119 5-letter words. Download Here is a file that contains 10119 5-letter words.Find a few start-target words for it and test your solution.

Opening and Reading Files
This main.cpp file shows  Download This main.cpp file showshow to open an input file and read from it. It also show how to read and store start-target files. Compile and run this program with a dictionary file and its corresponding start-target file from the zip-file that contain sample input. Compile and run it like this:

g++ -std=c++20 main.cpp
./a.out nameOfDictionaryFile nameOfStartTargetFile
