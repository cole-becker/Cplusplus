#ifndef LANDMARK_H
#define LANDMARK_H

#include <string>

class Landmark {
public:
    Landmark(const std::string& name, int price, const std::string& effect)
        : name(name), price(price), effect(effect), built(false) {}

    const std::string& getName() const { return name; }
    int getPrice() const { return price; }
    const std::string& getEffect() const { return effect; }
    bool isBuilt() const { return built; }
    void build() { built = true; }

private:
    std::string name;
    int price;
    std::string effect;
    bool built; // true if the landmark has been built
};

#endif
