#pragma once

#include <iostream>
#include "Player.h"
using namespace std;

class World; // Forward declaration
class Player;

class Unit {
    protected:
        int sightRange;
    
    public:
        Unit(int s) : sightRange(s) {}
        int getSight() { return sightRange; }
        virtual ~Unit() {}
        virtual string getName() = 0;
        virtual void Action(int &playerNum, World& world) = 0;
};