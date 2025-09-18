#include <iostream>
using namespace std;

class Grid {
    int gridSize = 37;
    bool g[37+1][37+1] = {};
	bool gridTwo[37+1][37+1] = {};
    
    public:
        Grid(){};
        
        void printGrid(){
            for (int a = 1; a < gridSize; a++) {        
                for (int b = 1; b < gridSize; b++) {            
                    if (g[a][b] == true) {                
                        cout << " O ";            
                    }
                    else {                
                        cout << " . ";            
                    }
                    if (b == gridSize - 1) {
                        cout << endl;
                    }        
                }
            }
        }
        void insertCoordinates(string numberOfCells) {
            for (int i = 0; i < stoi(numberOfCells); i++) { 
                cout << "Enter the coordinates of cell " << i + 1 << " : ";
                cin >> x >> y;	    
                g[x][y] = true;
                printGrid();	  
            }
        }
    
        void compareGrid() {
            for (int a = 0; a < gridSize; a++) {
                for (int b = 0; b < gridSize; b++) {
                    gridTwo[a][b] = g[a][b];                
                }
            }
        }
    
        void determineState() {
            bool referenceGrid[37+1][37+1] = {};  
            for (int a = 0; a < gridSize; a++) {
                for (int b = 0; b < gridSize; b++) {
                    referenceGrid[a][b] = g[a][b];                
                }
            }
            for (int a = 1; a < gridSize; a++) {
                for (int b = 1; b < gridSize; b++) {
                    int alive = 0;                    
                    for (int c = -1; c < neighborhoodSize; c++) {
                        for (int d = -1; d < neighborhoodSize; d++) {                            
                            if (!(c == 0 && d == 0)) {
                                if (gridTwo[a+c][b+d]) {                            
                                    ++alive;
                                }                            
                            }
                        }                    
                    }
                    if (alive < 2) {
                        g[a][b] = false;
                    }
                    else if (alive == 3) {
                        g[a][b] = true;
                    }
                    else if (alive > 3) {
                        g[a][b] = false;
                    }
                }
            }
        }
};