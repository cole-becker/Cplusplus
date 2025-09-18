#pragma once
#include "Technology.h"

class Collector : public Technology {
public:
    Collector() : Technology("Collector") {}

    void applyEffect() override {
        std::cout << "Unlocked the ability to make collectors and 2x production\n";
        
    }
};
