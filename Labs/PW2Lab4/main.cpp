#include "globals.h"
#include "commands.h"
#include "gameMap.h"
#include "robots.h"
#include "gamePlay.h"
#include <iostream>

// Function: main
// Purpose: Initializes the game, including setting up the map, command list, and robot conditions, and then starts the gameplay.
// Input: None
// Output: Returns 0 upon successful completion.
int main(int argc, char* argv[]){
    srand(time(NULL));
    
    string map_file = "";
    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            string arg = argv[i];

            if (arg == "-v") {
                verbose = true;
            }
    
            else if (arg.find(".txt") != string::npos) {
                map_file = arg; 
            }
        }
    }
    
    char** game_map;
    if (map_file != "") {
        game_map = buildMap(map_file);
    } else {
        game_map = buildMap();  
    }
    
    string* command_list = buildCommandList();
    
    do{
        cout << "Choose a number of players (2-4):" << endl;
        cin >> player_count;
    } while(player_count < 2 || player_count > 4);
    
    int** robot_conditions = getRobotPositions(game_map);
    playGame(game_map, command_list, robot_conditions);
}

