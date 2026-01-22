Language: C++

Setup: Use makefile to run project. Can be run in any IDE, just make sure to run the project in the codebase folder. Recommended to use terminal to run code, just copy g++ command into zsh terminal and then use the command towards the bottom of this writeup to run the project with any of the provided test cases.

Execution: This project contains a basic implementation of a djikstra's algorithim to run on a undirected weighted graph, where all edge weights are 1. 

The specific task is to run dijkstras from all verticies which have an odd edge weight.
    
The expected input for this project will come in the following format:
6 5
1 2
3 2
2 4
4 5
6 5

With the first two integers indicating V, number of verticies, and E being number of edges, so 6 and 5 respectively.

Included in the zip is some sample test cases which could be used to run the project.

To run the test cases use this format

./encoder < input.txt

With input being any applicable txt file.
