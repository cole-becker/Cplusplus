#include "globals.h"
#include "commands.h"
#include "gamePlay.h"
#include "gameMap.h"
#include "robots.h"

// Function: touchCheckPoint
// Purpose: Processes the interaction when a robot touches a checkpoint, updating the robot's conditions and checking for game completion.
// Inputs: A 2D array of chars representing the game map, and a 2D array of integers representing robot conditions.
// Output: A boolean indicating if the game has finished (true if finished).
bool touchCheckPoint(char** game_map, int** robot_conditions) {
    bool finished_game = false;
        
    for (int i = 0; i < player_count; i++){
        if (robot_conditions[i][damage_id] < 10){
            if (game_map[robot_conditions[i][robot_y_id]][robot_conditions[i][robot_x_id]] == 'r'){
                robot_conditions[i][damage_id] -= 1;
                robot_conditions[i][start_robot_x_id] = robot_conditions[i][robot_x_id];
                robot_conditions[i][start_robot_y_id] = robot_conditions[i][robot_y_id];
            }
            else if (game_map[robot_conditions[i][robot_y_id]][robot_conditions[i][robot_x_id]] == '1'+robot_conditions[i][recent_flag_id]){
                robot_conditions[i][recent_flag_id]++;
                robot_conditions[i][start_robot_x_id] = robot_conditions[i][robot_x_id];
                robot_conditions[i][start_robot_y_id] = robot_conditions[i][robot_y_id];
                if (robot_conditions[i][recent_flag_id] == 3){
                    finished_game = true;
                }
            }
        }
    }
    return finished_game;
}

// Function: runPrograms
// Purpose: Executes the programs (sequence of commands) for each robot, updates the game state, and checks for game completion.
// Inputs: A 2D array of chars for the game map, a 2D array of integers for robot conditions, and a 3D array of strings representing the programs for each robot.
// Output: A boolean indicating if the game has finished (true if finished).
bool runPrograms(char** game_map, int** robot_conditions, string*** programs) {
    bool game_over = false;

    for (int i = 0; i < 5; i++) {
        string* register_i_priority[4];
        int robot_order[] = {0, 1, 2, 3};
        for (int j = 0; j < player_count; j++) {
            register_i_priority[j] = programs[j][i];
        }

        // Sort commands
        bool sorted = false;
        while (!sorted) {
            sorted = true;
            for (int j = 0; j < player_count - 1; j++) {
                if (register_i_priority[j] < register_i_priority[j + 1] 
                    || (register_i_priority[j] == register_i_priority[j + 1] 
                    && rand()%2 == 0)) {
                    swap(register_i_priority[j], register_i_priority[j + 1]);
                    swap(robot_order[j], robot_order[j + 1]);
                    sorted = false;
                }
            }
        }

        for (int j = 0; j < player_count; j++) {
            int robot_number = robot_order[j];
            if (!(robot_conditions[robot_number][damage_id] > 9) 
                && !(robot_conditions[robot_number][reboot_id] == 2)){
                runCommand(game_map, robot_conditions, robot_number, programs[robot_number][i]);
                if (verbose){
                    drawMap(game_map, robot_conditions);
                }
            }
        }
        boardElementsMove(game_map,robot_conditions);
        if (verbose){
            drawMap(game_map, robot_conditions);
        }
        laserFire(game_map,robot_conditions);
        game_over = touchCheckPoint(game_map,robot_conditions);
        if (game_over){
            break;
        }
    }
    return game_over;
}

// Function: assembleProgram
// Purpose: Allows a player to assemble a program (sequence of commands) for a robot by choosing from a list of available commands.
// Inputs: A reference to a pointer to an array of command strings, and an integer representing the number of commands available.
// Output: A pointer to an array of strings representing the assembled program.
string** assembleProgram(string** &commands, int num_of_commands){
    if (num_of_commands < 5){
        cout << "Locked Registers:" << endl;
        for (int j = num_of_commands; j < 5; j++){
            cout << "Register " << j << ": ";
            printCommandCard(*commands[j]);
            cout << endl;
        }
    }
    bool duplicates = true;
    string** program = new string*[5];
    int commands_to_assign = num_of_commands > 5 ? 5 : num_of_commands;
    int* choices = new int[commands_to_assign];
    
    while(duplicates){
        duplicates = false;
        cout << "Commands Available:" << endl;
        for (int i = 0; i < num_of_commands; i++){
            cout << i << ": ";
            printCommandCard(*commands[i]);
            cout << endl;
        }
                
        for (int i = 0; i < commands_to_assign; i++){
            cout << "Choose a command for Register " << i << ":" << endl;
            int choice;
            cin >> choice;
            program[i] = commands[choice];
            choices[i] = choice;
        }
        for (int i = 0; i < commands_to_assign; i++){
            if (duplicates) 
                break;
            
            for (int j = i+1; j < commands_to_assign; j++){
                if (choices[i] == choices[j]){
                    duplicates = true;
                    break;
                }
            }
        }
        if (duplicates){
            cout << "Cannot choose the same command multiple times; try again!" << endl;
        }
    }
    delete[] choices;
    for (int i = commands_to_assign; i < 5; i++){
        program[i] = commands[i];
    }
    return program;
}

// Function: powerDownTurn
// Purpose: Processes the power-down turn for a robot, resetting its damage and setting its reboot status.
// Inputs: A 2D array of integers representing robot conditions, and an integer indicating the index of the robot powering down.
// Output: None (the robot's condition array is updated directly).
void powerDownTurn(int** robot_conditions, int player_index) {
    cout << "Power Down this turn..." << endl;
    robot_conditions[player_index][damage_id] = 0;
    robot_conditions[player_index][reboot_id] = 2;
    if (robot_conditions[player_index][robot_x_id] == -1) {
        robot_conditions[player_index][robot_x_id] = robot_conditions[player_index][start_robot_x_id];
        robot_conditions[player_index][robot_y_id] = robot_conditions[player_index][start_robot_y_id];
    }
}

// Function: normalTurn
// Purpose: Processes a normal turn for a robot, including drawing commands, assembling a program, and deciding on a potential power-down.
// Inputs: A 2D array of chars for the game map, an array of strings for the command list, a 2D array of integers for robot conditions, a 3D array of strings for programs, the index of the current player, and a reference to a pointer to an array of command strings.
// Output: None (the game state is updated directly).
void normalTurn(char** game_map, string* command_list, int** robot_conditions, string*** programs, int player_index, string** &commands) {
    robot_conditions[player_index][reboot_id] = 0;
    int num_of_commands = 9 - robot_conditions[player_index][damage_id];
    drawCommands(commands, num_of_commands, command_list);
    if (num_of_commands < 5) {
        for (int j = num_of_commands; j < 5; j++) {
            commands[j] = programs[player_index][j];
        }
    }
    string** program = assembleProgram(commands, num_of_commands);
    for (int j = 0; j < 5; j++) {
        programs[player_index][j] = program[j];
    }

    cout << "Power Down Next Turn? Y/N" << endl;
    string power_down;
    cin >> power_down;
    if (power_down == "Y" || power_down == "y") {
        robot_conditions[player_index][reboot_id] = 1;
    }
}

// Function: executePlayerTurn
// Purpose: Executes the turn for a player, including drawing the map, handling power-down turns, and processing normal turns.
// Inputs: A 2D array of chars for the game map, an array of strings for the command list, a 2D array of integers for robot conditions, a 3D array of strings for programs, and an integer representing the index of the current player.
// Output: None (the game state is updated directly).
void executePlayerTurn(char** game_map, string* command_list, int** robot_conditions, string*** programs, int player_index) {
    drawMap(game_map, robot_conditions);
    char player_label = 'A' + player_index;

    printf("Player %c's turn\n", player_label);
    cout << "Damage Taken: " << robot_conditions[player_index][damage_id] << endl;

    if (robot_conditions[player_index][reboot_id] == 1) {
        powerDownTurn(robot_conditions, player_index);
    } else {
        string** commands = new string*[9];
        normalTurn(game_map, command_list, robot_conditions, programs, player_index, commands);
        delete[] commands;
    }
}

// Function: declareWinner
// Purpose: Declares the winner(s) of the game by checking which robots have touched all checkpoints.
// Input: A 2D array of integers representing robot conditions.
// Output: None (console output only).
void declareWinner(int** robot_conditions) {
    for (int i = 0; i < player_count; i++) {
        if (robot_conditions[i][recent_flag_id] == 3) {
            printf("Player %c wins!\n", 'A' + i);
        }
    }
}

// Function: playGame
// Purpose: Manages the gameplay, including executing turns for each player, checking for game end, and declaring the winner.
// Inputs: A 2D array of chars representing the game map, an array of strings for the command list, and a 2D array of integers for robot conditions.
// Output: None (the game state is updated and the winner is declared directly).
void playGame(char** game_map, string* command_list, int** robot_conditions) {
    string*** programs = new string**[player_count];
    for (int i = 0; i < player_count; i++) {
        programs[i] = new string*[5];
        for (int j = 0; j < 5; j++) {
            programs[i][j] = nullptr;
        }
    }
    
    bool game_over = false;
    do {
        for (int i = 0; i < player_count; i++) {
            executePlayerTurn(game_map, command_list, robot_conditions, programs, i);
        }
        
        game_over = runPrograms(game_map, robot_conditions, programs);
    } while (!game_over);
    
    declareWinner(robot_conditions);
}

// Function: createRobotConditionsArray
// Purpose: Creates and initializes the robot conditions array based on the number of players.
// Input: An integer representing the number of players (robots).
// Output: A 2D array of integers representing the initial conditions of each robot.
int** createRobotConditionsArray(int player_count) {
    int** robot_conditions = new int*[player_count];
    for (int i = 0; i < player_count; i++) {
        robot_conditions[i] = new int[8];

        robot_conditions[i][direction_id] = 0; //direction facing
        robot_conditions[i][damage_id] = 0; //damage taken
        robot_conditions[i][reboot_id] = 0; //1 if rebooting
        robot_conditions[i][recent_flag_id] = 0; //most recent flag
    }
    return robot_conditions;
}

// Function: getRobotPositions
// Purpose: Retrieves and sets initial positions of robots from the game map, initializing their condition arrays.
// Input: A 2D array of chars representing the game map.
// Output: A 2D array of integers representing the initial conditions and positions of each robot.
int** getRobotPositions(char** game_map) {
    int** robot_conditions = createRobotConditionsArray(player_count);

    // Get Robot Positions and remove Robots from the game map
    for (int i = 0; i < map_size_y; i++) {
        for (int j = 0; j < map_size_x; j++) {
            if (game_map[i][j] == 'D') {
                if (player_count < 4) {
                    game_map[i][j] = '.';
                } else {
                    game_map[i][j] = '.';
                    setRobotPositions(game_map, robot_conditions, 3, i, j);
                }
            } else if (game_map[i][j] == 'C') {
                if (player_count == 2) {
                    game_map[i][j] = '.';
                } else {
                    game_map[i][j] = '.';
                    setRobotPositions(game_map, robot_conditions, 2, i, j);
                }
            } else if (game_map[i][j] == 'B') {
                game_map[i][j] = '.';
                setRobotPositions(game_map, robot_conditions, 1, i, j);
            } else if (game_map[i][j] == 'A') {
                game_map[i][j] = '.';
                setRobotPositions(game_map, robot_conditions, 0, i, j);
            }
        }
    }

    return robot_conditions;
}