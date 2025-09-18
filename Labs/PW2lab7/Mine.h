#pragma once

#include <iostream>
#include "Building.h"
#include "Player.h"
using namespace std;

class Mine : public Building {
private:
    int unit_production_rate = 1;
    
public:
    Mine() : Building("Mine") {}
    
    void activate(Player &player) {
        player.addStone();
        cout << "You receive " << unit_production_rate << " stone from the " << name << "!" << endl;
    }
    
    string getName() {
        return "Mine";
    }
};