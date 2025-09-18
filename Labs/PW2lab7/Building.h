#pragma once

#include <iostream>
#include "Player.h"
using namespace std;

class Player;

class Building {
protected:
    string name;

public:
    Building(string name) : name(name) {}
    virtual ~Building() {}
    virtual void activate(Player &player) = 0;
    virtual string getName() = 0;
};