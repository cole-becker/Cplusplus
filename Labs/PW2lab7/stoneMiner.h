#pragma once

#include <iostream>
#include "Unit.h"
#include "Player.h"
using namespace std;

class stoneMiner : public Unit {
private:
    int stone_gather_rate = 2;  // Collects 2 stone per turn

public:
    stoneMiner() : Unit(1) {}

    void Action(int &playerNumber, World &world) {
        cout << "Player " << playerNumber + 1 << "'s stoneMiner gathers " << stone_gather_rate << " stone!\n";
    }

    int getStoneGatherRate() const { return stone_gather_rate; }
    
    string getName() { return "stoneMiner"; }
};