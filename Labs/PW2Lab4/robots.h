#pragma once
using namespace std;
#include <iostream>
#include <fstream>
#include <ctime>


void fall(int** robot_conditions, int robot_number);

void move(char** game_map, int** robot_conditions, int robot_number, int direction);

void runCommand(char** game_map, int** robot_conditions, int robot_number, string* command);

void laserFire(char** game_map, int** robot_conditions);