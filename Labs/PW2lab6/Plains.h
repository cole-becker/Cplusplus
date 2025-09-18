#ifndef PLAINS_H
#define PLAINS_H

#include "Terrain.h"

class Plains : public Terrain {
public:
    std::string getType() const override { return "Plains"; }
    char getSymbol() { return '.'; }
};

#endif // PLAINS_H
