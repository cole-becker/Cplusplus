#include "globals.h"
#include "gameMap.h"
#include "robots.h"

// Function: buildMap
// Purpose: Reads a map file named 'roborally_map.txt', and creates a dynamic 2D character array representing the game map.
// Input: None
// Output: A pointer to a 2D character array containing the game map, or nullptr if the file cannot be opened.    
char** buildMap(string filename) {
    ifstream map_file(filename);

    if (!map_file.is_open()) {
        cout << "Error: Missing Map File!" << endl;
        return nullptr;
    }

    string line;
    map_size_y = 0;
    if (getline(map_file, line)) {
        map_size_x = line.length();
        map_size_y++;
    }

    while (getline(map_file, line)) {
        map_size_y++;
    }

    map_file.close();

    map_file.open(filename);
    char** game_map = new char*[map_size_y];
    for (int i = 0; i < map_size_y; i++) {
        game_map[i] = new char[map_size_x];
        map_file.getline(game_map[i], map_size_x + 1);
    }

    map_file.close();
    
    return game_map;
}

// Function: drawMap
// Purpose: Prints the game map to the console with robots placed on their current positions and also prints additional information about robot statuses.
// Inputs: A 2D array of chars representing the game map, and a 2D array of integers representing the conditions of each robot.
// Output: None (console output only).
void drawMap(char** game_map, int** robot_conditions) {
    for (int i = 0; i < map_size_y; i++) {
        for (int j = 0; j < map_size_x; j++) {
            bool placed_robot = false;
            for (int k = 0; k < player_count; k++) {
                if (i == robot_conditions[k][robot_y_id] && j == robot_conditions[k][robot_x_id]) {
                    placed_robot = true;
                    cout << static_cast<char>('A' + k);
                }
            }
            if (!placed_robot) {
                cout << game_map[i][j];
            }
            cout << ' ';
        }
        cout << endl;
    }
    
    cout << endl << "Beneath Robots:" << endl;
    for (int i = 0; i < player_count; i++) {
            if (robot_conditions[i][robot_x_id] != -1){
            char robot_id = 'A' + i;
            cout << robot_id << " is on: " << game_map[robot_conditions[i][robot_y_id]][robot_conditions[i][robot_x_id]] << endl;
        }
    }

    cout << endl << "Robot Directions:" << endl;
    for (int i = 0; i < player_count; i++) {
        char robot_id = 'A' + i;
        char direction_symbol = "^>v<"[robot_conditions[i][direction_id]];
        cout << robot_id << " facing: " << direction_symbol << endl;
    }
    cout << "******************************" << endl;
}

// Function: boardElementsMove
// Purpose: Moves robots based on board elements like conveyor belts or gears.
// Inputs: A 2D array of chars representing the game map, and a 2D array of integers representing robot conditions.
// Output: None (the game state is updated directly).
void boardElementsMove(char** game_map, int** robot_conditions) {
    bool has_moved[player_count] = {false};
    int x_coords[player_count] = {0};
    int y_coords[player_count] = {0};
    
    for (int i = 0; i < player_count; i++) {
        x_coords[i] = robot_conditions[i][robot_x_id];
        y_coords[i] = robot_conditions[i][robot_y_id];
        if (x_coords[i] < 0){ //robot fell
            has_moved[i] = true;
        }
    }
    
    for (int i = 0; i < player_count; i++) {
        if (robot_conditions[i][robot_x_id] != x_coords[i] || robot_conditions[i][robot_y_id] != y_coords[i]) {
            has_moved[i] = true;
        }
        
        if (!has_moved[i]) {
            char current_element = game_map[robot_conditions[i][robot_y_id]][robot_conditions[i][robot_x_id]];
            switch (current_element) {
                case '^':
                    move(game_map, robot_conditions, i, 0);
                    has_moved[i] = true;
                    break;
                case '>':
                    move(game_map, robot_conditions, i, 1);
                    has_moved[i] = true;
                    break;
                case 'v':
                    move(game_map, robot_conditions, i, 2);
                    has_moved[i] = true;
                    break;
                case '<':
                    move(game_map, robot_conditions, i, 3);
                    has_moved[i] = true;
                    break;
            }
        }
        if (has_moved[i] && !(x_coords[i] < 0)){ 
            cout << "Robot " << char('A'+i) << " moved by conveyor belt!" << endl; 
        }
    }
}

// Function: setRobotPositions
// Purpose: Sets the starting and current positions of a robot on the game map.
// Inputs: A 2D array of chars for the game map, a 2D array of integers for robot conditions, integers for the player index, starting y-coordinate, and starting x-coordinate.
// Output: None (the robot's condition array is updated directly).
void setRobotPositions(char** game_map, int** robot_conditions, int player_index, int start_y, int start_x) {
    robot_conditions[player_index][start_robot_y_id] = start_y;
    robot_conditions[player_index][start_robot_x_id] = start_x;
    robot_conditions[player_index][robot_y_id] = start_y;
    robot_conditions[player_index][robot_x_id] = start_x;
}