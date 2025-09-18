#include "globals.h"
#include "commands.h"
// Function: buildCommandList
// Purpose: Reads a file named 'roborally_card_list.txt' and creates an array of strings where each element is a command card.
// Input: None
// Output: A pointer to the array of strings where each element represents a robot command.
string* buildCommandList(){
    ifstream command_file;
    command_file.open("roborally_card_list.txt");
    string* command_list = new string[num_of_commands];
    int i = 0;
    while(getline(command_file,command_list[i])){
        i++;
    }
    return command_list;
}

// Function: getRandomCommand
// Purpose: Selects a random command from the command list.
// Input: Pointer to an array of strings representing the command list.
// Output: A pointer to the selected command string.
string* getRandomCommand(string* command_list){
    return command_list+rand()%num_of_commands;
}

// Function: printCommandCard
// Purpose: Prints the full name of a command based on its shorthand notation.
// Input: A string representing the command shorthand (e.g., "UT" for U-turn).
// Output: None (console output only).
void printCommandCard(string command) {
    if (command == "UT") {
        cout << "U-turn";
    } else if (command == "RL") {
        cout << "Rotate Left";
    } else if (command == "RR") {
        cout << "Rotate Right";
    } else if (command == "B1") {
        cout << "Backwards 1";
    } else if (command[0] == 'M') {
        int distance = command[1] - '0';
        cout << "Move " << distance;
    }
}

// Function: drawCommands
// Purpose: Draws a specified number of random commands from the command list and assigns them to the provided commands array.
// Inputs: A pointer to an array of string pointers to store the drawn commands, the number of commands to draw, and the command list.
// Output: None (the drawn commands are assigned to the commands array).
void drawCommands(string** commands, int num_of_commands,string* command_list){
    for (int j = 0; j < num_of_commands; j++){
        commands[j] = getRandomCommand(command_list);
    }
}