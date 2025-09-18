#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include "Card.h"
#include "Landmark.h"

class Player {
public:
    Player(int id) : identifier(id), coins(STARTING_COINS), hasTrainStation(false), hasShoppingMall(false), hasAmusementPark(false), hasRadioTower(false) {}

    int getIdentifier() const { return identifier; }
    int getCoins() const { return coins; }
    void addCoins(int amount) { coins += amount; }
    void addCard(Card& card) { 
        card.setOwnerID(identifier); // Set the card's owner to this player
        cards.push_back(card); 
    }
    void removeCoins(int n) { coins -= n; }
    void addLandmark(Landmark& landmark) { landmarks.push_back(landmark); }
    bool buildLandmark(int index) {
        if (index >= 0 && index < landmarks.size() && !landmarks[index].isBuilt() && coins >= landmarks[index].getPrice()) {
            coins -= landmarks[index].getPrice();
            landmarks[index].build();
            applyLandmarkEffect(landmarks[index]);
            return true;
        }
        return false;
    }
    bool hasBuiltAllLandmarks() const {
        for (const Landmark& landmark : landmarks) {
            if (!landmark.isBuilt()) {
                return false;
            }
        }
        return true;
    }
    bool ownsCard(const std::string& cardName) const {
        for (const Card& card : cards) {
            if (card.getName() == cardName) {
                return true;
            }
        }
        return false;
    }
    const std::vector<Card>& getCards() const { return cards; }
    const std::vector<Landmark>& getLandmarks() const { return landmarks; }

    bool hasTrainStation;
    bool hasShoppingMall;
    bool hasAmusementPark;
    bool hasRadioTower;

private:
    int identifier;
    int coins;
    std::vector<Card> cards;
    std::vector<Landmark> landmarks;

    void applyLandmarkEffect(const Landmark& landmark) {
        if (landmark.getName() == "Train Station") {
            hasTrainStation = true;
        } else if (landmark.getName() == "Shopping Mall") {
            hasShoppingMall = true;
        } else if (landmark.getName() == "Amusement Park") {
            hasAmusementPark = true;
        } else if (landmark.getName() == "Radio Tower") {
            hasRadioTower = true;
        }
    }
};

#endif
