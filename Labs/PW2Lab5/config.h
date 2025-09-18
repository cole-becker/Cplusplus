#include <iostream>
#include <fstream>
using namespace std;

int gridSize = 37;
int x,y;
int sleepTimeInitial = 2000000;
int sleepTimeUpdate = 200000;
int neighborhoodSize = 2;
bool g[37+1][37+1] = {};
bool gridTwo[37+1][37+1] = {};
string blueColor = "\033[34m";
string greenColor = "\033[32m";
string colorOff = "\033[0m";
string clearConsole = "\033[2J\033[1;1H";
string printRules = 
"\033[31m"
"\033[2J;\033[1;1H"
"                         THE GAME OF life - Implementation in C++\n"
"\n"
"\n"
"\n"
"Also known simply as Life, \n"
"Conway's Game of Life is a cellular automaton devised by the British mathematician John Horton Conway in 1970.\n"
"\n"
"Rules:\n"
"The universe of the Game of life is an infinite two-dimensional orthogonal grid of square cells,\n"
"each of which is in one of two possible states, life or dead. Every\n"
"cell interacts with its eight neighbours, which are the cells that are horizontally, vertically, or diagonally adjacent.\n"
"At each step in time, the following transitions occur:\n"
"1. Any live cell with fewer than two live neighbours dies, as if caused by under-population.\n"
"2. Any live cell with two or three live neighbours lives on to the next generation.\n"
"3. Any live cell with more than three live neighbours dies, as if by over-population.\n"
"4. Any dead cell with exactly three live neighbours becomes a live cell, as if by reproduction.\n"
"\n"
"O - living cell\n"
". - dead cell\n"
"\n";