#pragma once

#include "Terrain.h"

class Quicksand : public Terrain {
public:
    std::string getType() const override { return "Quicksand"; }
    char getSymbol() { return '~'; }
};