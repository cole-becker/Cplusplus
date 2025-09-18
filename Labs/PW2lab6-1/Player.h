#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include "Unit.h"
#include <iostream>
using namespace std;

class Unit;

class Player {
private:
    //TODO: Add a vector of unit pointers
    vector<Unit*> Units;

public:
    Player();
    //TODO: Declare a function to add a unit to the vector
    void addUnit(Unit* unit);
    // Other member functions...
    vector<Unit*>& getUnits();
};


#endif // PLAYER_H
