#pragma once
using namespace std;
#include <iostream>
#include <fstream>
#include <ctime>


bool touchCheckPoint(char** game_map, int** robot_conditions);

bool runPrograms(char** game_map, int** robot_conditions, string*** programs);

string** assembleProgram(string** &commands, int num_of_commands);

void powerDownTurn(int** robot_conditions, int player_index);

void normalTurn(char** game_map, string* command_list, int** robot_conditions, string*** programs, int player_index, string** &commands);

void executePlayerTurn(char** game_map, string* command_list, int** robot_conditions, string*** programs, int player_index);

void declareWinner(int** robot_conditions);

void playGame(char** game_map, string* command_list, int** robot_conditions);

int** createRobotConditionsArray(int player_count);

int** getRobotPositions(char** game_map);