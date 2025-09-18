#include "globals.h"
#include "robots.h"
#include "commands.h"

// Function: fall
// Purpose: Simulates a robot falling off the map, updating the robot's condition to reflect damage and reboot status.
// Inputs: A 2D array of integers representing the robot conditions, and an integer indicating the index of the fallen robot.
// Output: None (the robot's condition array is updated directly).
void fall(int** robot_conditions, int robot_number){
    cout << "Robot " << char('A'+robot_number) << " fell!" << endl;
    robot_conditions[robot_number][damage_id] = 10;
    robot_conditions[robot_number][reboot_id] = 1;
    robot_conditions[robot_number][robot_x_id] = -1;
    robot_conditions[robot_number][robot_y_id] = -1;
}

// Function: move
// Purpose: Moves a robot in the specified direction, handling interactions with the map and other robots, including falling and pushing.
// Inputs: A 2D array of chars representing the game map, a 2D array of integers for robot conditions, the index of the moving robot, and an integer representing the direction of movement.
// Output: None (the game state is updated directly).
void move(char** game_map, int** robot_conditions, int robot_number, int direction) {
    int& robot_y = robot_conditions[robot_number][robot_y_id];
    int& robot_x = robot_conditions[robot_number][robot_x_id];
    
    switch (direction) {
        case 0:
            robot_y -= 1;
            break;
        case 1:
            robot_x += 1;
            break;
        case 2:
            robot_y += 1;
            break;
        case 3:
            robot_x -= 1;
            break;
    }
    // Check for going off edge
    if (robot_y >= map_size_y || robot_y < 0 || robot_x >= map_size_x || robot_x < 0) {
        fall(robot_conditions, robot_number);
    }
    // Check for falling
    else if (game_map[robot_y][robot_x] == 'x') {
        fall(robot_conditions, robot_number);
    }
     else{
    // Check for pushing
        for (int i = 0; i < player_count; i++) {
            if (i != robot_number && robot_conditions[i][robot_x_id] == robot_x && robot_conditions[i][robot_y_id] == robot_y) {
                move(game_map, robot_conditions, i, direction);
            }
        }
    }
}

// Function: runCommand
// Purpose: Executes a given command for a robot, updating the game state accordingly.
// Inputs: A 2D array of chars for the game map, a 2D array of integers for robot conditions, the index of the robot executing the command, and a pointer to the string representing the command.
// Output: None (the game state is updated directly).
void runCommand(char** game_map, int** robot_conditions, int robot_number, string* command){
    
        cout << "Robot " << char('A'+robot_number) << " Command: ";
        printCommandCard(*command);
        cout << ", Priority: " << command << endl;
        cout << endl;
        
        if (*command == "UT"){
            robot_conditions[robot_number][direction_id] += 2;
            robot_conditions[robot_number][direction_id] = robot_conditions[robot_number][direction_id] % 4;
        }
        else if (*command == "RL"){
            robot_conditions[robot_number][direction_id] -= 1;
            if (robot_conditions[robot_number][direction_id] == -1){
                robot_conditions[robot_number][direction_id] = 3;
            }
        }
        else if (*command == "RR"){
            robot_conditions[robot_number][direction_id] += 1;
            robot_conditions[robot_number][direction_id] = robot_conditions[robot_number][direction_id] % 4;
        }
        else if (*command == "B1"){
            move(game_map, robot_conditions, robot_number, (robot_conditions[robot_number][direction_id]+2)%4);
        }
        else if (*command == "M1" || *command == "M2" || *command == "M3") {
            int movement_count = 1;
            if (*command == "M2") {
                movement_count = 2;
            } else if (*command == "M3") {
                movement_count = 3;
            }

            for (int i = 0; i < movement_count; i++) {
                if (!(robot_conditions[robot_number][damage_id] > 9)){
                    move(game_map, robot_conditions, robot_number, robot_conditions[robot_number][direction_id]);
                }
            }
        }
}

// Function: laserFire
// Purpose: Simulates robots firing lasers, potentially damaging other robots.
// Inputs: A 2D array of chars for the game map, and a 2D array of integers for robot conditions.
// Output: None (the game state is updated directly).
void laserFire(char** game_map, int** robot_conditions) {
    for (int i = 0; i < player_count; i++) {
        if (robot_conditions[i][damage_id] < 10){
            int direction = robot_conditions[i][direction_id];
            int x = robot_conditions[i][robot_x_id];
            int y = robot_conditions[i][robot_y_id];

            int dx = 0;
            int dy = 0;

            if (direction == 0)
                dy = -1;
            else if (direction == 1)
                dx = 1;
            else if (direction == 2)
                dy = 1;
            else if (direction == 3)
                dx = -1;

            bool laser_hit_a_robot = false;

            while (x >= 0 && x < map_size_x && y >= 0 && y < map_size_y) {
                for (int k = 0; k < player_count; k++) {
                    if (k != i && robot_conditions[k][robot_x_id] == x && robot_conditions[k][robot_y_id] == y) {
                        robot_conditions[k][damage_id]++;
                        laser_hit_a_robot = true;
                        cout << "Robot " << char('A'+i) << "'s laser hit Robot " << char('A'+k) << "!" << endl;
                        break;
                    }
                }

                if (laser_hit_a_robot)
                    break;

                x += dx;
                y += dy;
            }
        }
    }
}
