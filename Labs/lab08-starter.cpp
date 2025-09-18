#include <iostream>
#include <iomanip>
#include <algorithm>
using namespace std;

const int MEMORY_SIZE = 10;  // Size of the computer memory

/* 
Function to read value from memory
The user chooses a memory register index (0-9), and the program should print both
the address of that register as well as the value stored there.
Print a message if the register index is not valid.
*/
void readValue(string* memory) {
    //TODO: Write this function!
    int index;
    cout << "Enter the index of the register to read (0-9): ";
    cin >> index;
    string* ptr = &memory[index];
    if (index >= 0 && index < MEMORY_SIZE){
        cout << "Value at register " << index << " (" << ptr << ')' << " is: " << *ptr;
    }
    else {
        cout << "Error: Index " << index << " not valid." << endl;
        return;
    }
}

/*
Function to write value to memory
The user chooses a memory register (0-9) and enters any amount of text to be stored in that register.
The user indicates when to stop using a blank line of text.
*/
void writeValue(string* memory) {
    int writeAddress;
    cout << "Enter the memory register to write (0-9): ";
    cin >> writeAddress;
    cin.ignore();  // Ignore the newline character from previous input to avoid errors with getline

    //TODO: Read in any number of lines of text from the user and store them in a string
    //Do this until the user hits enter on a empty new line
    //Hint: inputLine.empty() can be used to see if the user entered a blank line
    string input_line;
    string result;
    cout << "Enter the text (hit enter on an empty line to finish):" << endl;
    while (true){
        getline(cin, input_line);
        if (input_line.empty()){
            break;
        }
        result += input_line + " ";
    }
        

    //TODO: Write the string into the correct memory register, using a string pointer
    string* ptr = memory + writeAddress;
    //Print a message if the string was correctly entered,
    //and print a different message to report if the memory register is invalid
    if (writeAddress >= 0 && writeAddress < MEMORY_SIZE){
        *ptr = result;
        cout << "Text has been successfully written to memory register " << writeAddress << "." << endl;
    }
    else {
        cout << "Invalid memory register: Text not saved." << endl;
    }
}

/*
Function to display the memory contents
Print the address of each memory register as well as the data stored there.
There will be MEMORY_SIZE registers in total.
*/
void displayMemory(string* memory) {
    //TODO: Write this function!
    for (int i = 0; i < MEMORY_SIZE; i++){
        cout << "Index " << i << " - " << "Address: " << &memory[i] << " Value: " << memory[i] << endl;
    }
}

/*
Function to search and print memory values containing the entered string.
The user enters a string to search for, and the program should print all
memory registers (with address) that contain the search string.

If the string is not found in memory, print:
"No memory values contain the entered string."
*/
void SearchMemory(string* memory) {
    //TODO: write this function!
    bool found = false;
    string searchString;
    cout << "Please enter what string you would like to search for: ";
    cin >> searchString;

    for (int i = 0; i < MEMORY_SIZE; i++){
        if (memory[i].find(searchString) != -1){
            cout << "The string searched is located at index " << i << " and has address " << &memory[i] << endl;
            found = true;
        }
    }

    if (!found){
        cout << "No memory values contain the entered string." << endl;
    }
}

/*
Given two string pointers, swap the values they point to.

This is not a call by reference function, which means that you need
to modify the values in memory, and you cannot change where the pointers
are pointing.
*/
void swapValues(string* str1, string* str2) {
    //TODO: write this function!
    string temp;
    temp = *str1;
    *str1 = *str2;
    *str2 = temp;
}

/*
This function asks the user for 2 memory registers, and swaps the values there. 
It should use the swapValues function to swap the values.
The only parameter is the computer memory.
If the users wants to swap multiple times, allow them to do so until they indicate
they do not want to.
*/
void rearrangeValues(string* memory){
    //TODO: write this function!
    while(true){
        int value1;
        cout << "Please enter the 1st memory register you would like to swap: ";
        cin >> value1;
        string* ptr1 = &memory[value1];

        int value2;
        cout << "Please enter the 2nd memory register you would like to swap: ";
        cin >> value2;
        string* ptr2 =&memory[value2];

        swapValues(ptr1, ptr2);
        displayMemory(memory);

        char again;
        cout << "Would you like to swap another registry? Y/y or N/n: ";
        cin >> again;

        if (tolower(again) == 'n'){
            return;
        }
    }
}

int main() {
    string memory[MEMORY_SIZE];  // Computer memory

    int choice;
    do {
        cout << "Memory Visualization Program" << endl;
        cout << "1. Read value from memory" << endl;
        cout << "2. Write value to memory" << endl;
        cout << "3. Display memory contents" << endl;
        cout << "4. Search values in memory" << endl;
        cout << "5. Rearrange values in memory" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                readValue(memory);
                break;
            case 2:
                writeValue(memory);
                break;
            case 3:
                displayMemory(memory);
                break;
            case 4:
                SearchMemory(memory);
                break;
            case 5:
                rearrangeValues(memory);
                break;
            case 6:
                cout << "Exiting program..." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
                break;
        }

        cout << endl;
    } while (choice != 6);

    return 0;
}