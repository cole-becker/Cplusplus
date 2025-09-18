#pragma once

#include <iostream>
#include "Unit.h"
#include "World.h"
using namespace std;

class Scout : public Unit {
public:
    Scout() : Unit(2) {}
    string getName() { return "Scout"; }
    
    void Action(int &playerNum, World& world){
        world.displayMapWithSight(playerNum, this->getSight(), this);
        string direction;
        cout << "Where would you like the move? (N, E, S, W)" << endl;
        cin >> direction;
        world.moveUnit(this, direction, playerNum);
    }
};