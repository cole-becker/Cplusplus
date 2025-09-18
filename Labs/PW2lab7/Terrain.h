#ifndef TERRAIN_H
#define TERRAIN_H

#include <string>
#include <iostream>
using namespace std;

class Terrain {
public:
    virtual ~Terrain() {}
    virtual std::string getType() const = 0;
    virtual char getSymbol() = 0;
};

#endif 
