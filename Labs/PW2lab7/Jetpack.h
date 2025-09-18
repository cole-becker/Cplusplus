#pragma once

#include <iostream>
#include "Unit.h"
#include "World.h"
using namespace std;

class Jetpack : public Unit {
public:
    Jetpack() : Unit(1) {}
    string getName() { return "Jetpack"; }
    
    void Action(int &playerNum, World& world){
        world.displayMapWithSight(playerNum, this->getSight(), this);
        string direction;
        cout << "Where would you like the move? (N, E, S, W)" << endl;
        cin >> direction;
        world.moveUnit(this, direction, playerNum);
    }
};