#ifndef CARD_H
#define CARD_H

#include <string>
#include <functional>
#include <vector>

class Player; // Forward declaration of Player class

class Card {
public:
    enum Color { BLUE, GREEN, PURPLE, RED };

    //TODO: add coinFunction to constructor
    Card(const std::string& name, const std::vector<int>& values, int price, Color color, int ownerID = 0, int totalCopies = -1, int (*cf)(std::vector<Player*> players, int ownerID) = nullptr)
        : name(name), triggerValues(values), price(price), color(color), ownerID(ownerID), totalCopies(totalCopies), availableCopies(totalCopies), coinFunction(cf) {}

    const std::vector<int>& getTriggerValues() const { return triggerValues; }
    int getPrice() const { return price; }
    const std::string& getName() const { return name; }
    int getOwnerID() const { return ownerID; }
    void setOwnerID(int id) { ownerID = id; }
    int getAvailableCopies() const { return availableCopies; }
    void decrementAvailableCopies() { if (availableCopies > 0) --availableCopies; }
    int getTotalCopies() const { return totalCopies; }
    Color getColor() const { return color; }
    std::string getColorCode() const;
    //TODO: Properly Implement the getCoins function below
    int getCoins(std::vector<Player*>& players) const { return coinFunction(players, ownerID); }

private:
    std::string name;
    std::vector<int> triggerValues;
    int price;
    Color color;
    int ownerID; // 0 if no one owns the card
    int totalCopies; // Total copies of the card
    int availableCopies; // Available copies of the card
    //TODO: add coinFunction
    int (*coinFunction) (std::vector<Player*> players, int ownerID);
};

std::string Card::getColorCode() const {
    switch (color) {
        case BLUE: return COLOR_BLUE;
        case GREEN: return COLOR_GREEN;
        case PURPLE: return COLOR_PURPLE;
        case RED: return COLOR_RED;
        default: return COLOR_RESET;
    }
}

#endif
