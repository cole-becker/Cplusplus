#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include "Unit.h"
#include "Building.h"
#include "Technology.h"
#include <iostream>
using namespace std;

class Unit;

class Player {
private:
    //TODO: Add a vector of unit pointers
    vector<Unit*> Units;
    vector<Building*> Buildings;
    vector<Technology*> Technologies;
    int stone = 0;
    

public:
    Player();
    //TODO: Declare a function to add a unit to the vector
    void addUnit(Unit* unit);
    void addBuilding(Building* building);
    vector<Building*> getBuildings() { return Buildings; }
    // Other member functions...
    vector<Unit*>& getUnits();
    void addStone() { stone += 1; }
    int getStone() { return stone; }
    void setStone(int x) { stone = x; } 
    
    void addTechnology(Technology* tech) { Technologies.push_back(tech); }
    void researchTechnology(Technology* tech);
    vector<Technology*> getTechnologies() { return Technologies; }
    
};


#endif // PLAYER_H
