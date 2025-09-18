#pragma once
using namespace std;
#include <iostream>
#include <fstream>
#include <ctime>


char** buildMap(string filename = "roborally_map.txt");

void drawMap(char** game_map, int** robot_conditions);

void boardElementsMove(char** game_map, int** robot_conditions);

void setRobotPositions(char** game_map, int** robot_conditions, int player_index, int start_y, int start_x);