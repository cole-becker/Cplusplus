#pragma once
using namespace std;
#include <iostream>
#include <fstream>
#include <ctime>

string* buildCommandList();

string* getRandomCommand(string* command_list);

void printCommandCard(string command);

void drawCommands(string** commands, int num_of_commands,string* command_list);