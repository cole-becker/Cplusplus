// Original author: Mario Talevski
// Modified by: Kevin and Cole
#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include <fstream>
#include <string>
#include <sstream>
#include "config.h"
#include "grid.cpp"

using namespace std;

int main(int argc, char* argv[]) {
    cout << printRules;
    usleep(sleepTimeInitial);
	Grid grid;
    
    if (argc == 2) {
        while (true) {
            string fileName = argv[1];
	    
            ifstream file(fileName);	               
            if (file.is_open()) { 
                cout << blueColor;		
                string line,xx,yy;
                while (getline(file,line)) {		    
                    stringstream ss(line);
                    getline(ss,xx,' ');		    
                    getline(ss,yy,' ');
                    x = stoi(xx);		    
                    y = stoi(yy);
                    g[x][y] = true;
                }		
                break;
	      
            } 
            else {	      
                cout << "No such file, try again." << endl;
            }	  
        }      
    }
    else {
        string numberOfCells;
        cout << "Enter the number of cells: ";
        cin >> numberOfCells;
        cout << endl;
        cout << blueColor;       
        grid.insertCoordinates(numberOfCells);      
    }
    
    string startGame;
    cout << "Grid setup is done. Start the game ? (y/n)" << endl; 
    grid.printGrid();    
    
    cin >> startGame;
    if (startGame == "y" || startGame == "Y") {        
        cout << greenColor;        
        while (true) {
            grid.printGrid();
            grid.compareGrid();
            grid.determineState();            
            usleep(sleepTimeUpdate);
            
            cout << clearConsole;
        }
    }
    else {        
        cout << colorOff;
        cout << clearConsole;
        return 0;
    }   
}



