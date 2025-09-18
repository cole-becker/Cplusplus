#pragma once

#include <string>
#include <iostream>
using namespace std;

class Technology {
protected:
    string name;
    bool researched;

public:
    Technology(string name) : name(name), researched(false) {}

    virtual ~Technology() {}

    virtual void research() {
        researched = true;
        std::cout << name << " has been researched!\n";
    }

    bool isResearched() const { return researched; }
    string getName() const { return name; }

    virtual void applyEffect() = 0;
};
