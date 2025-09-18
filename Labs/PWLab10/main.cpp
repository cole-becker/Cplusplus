#include <iostream>
#include <vector>
#include <cstdlib> // For rand() and srand()
#include <ctime>   // For time()
#include <functional>
#include "Constants.h"
#include "Player.h"
#include "Card.h"
#include "Landmark.h"
#include "CoinFunction.h"

void clearScreen() {
    // Clears the screen (works on most UNIX terminals and Windows)
    std::cout << "\033[2J\033[1;1H";
}

void initializePlayers(std::vector<Player>& players, int numPlayers) {
    for (int i = 0; i < numPlayers; ++i) {
        Player player(i + 1);
        // TODO: Add each player's starting cards
        player.addCard(WheatField);
        player.addCard(Bakery);
        
        // Add 4 landmarks to each player
        Landmark trainStation("Train Station", 4, "Allows the player to choose to roll 1 die or 2 dice");
        Landmark shoppingMall("Shopping Mall", 10, "Increases some card coin effects by 1");
        Landmark amusementPark("Amusement Park", 16, "Gives players an extra turn if they roll doubles");
        Landmark radioTower("Radio Tower", 22, "Lets the player reroll if they don't like their first roll");

        player.addLandmark(trainStation);
        player.addLandmark(shoppingMall);
        player.addLandmark(amusementPark);
        player.addLandmark(radioTower);

        players.push_back(player);
    }
}

int rollDie() {
    return rand() % 6 + 1;
}

std::pair<int, int> rollDice(Player& player) {
    int roll1 = rollDie();
    if (player.hasTrainStation) {
        char choice;
        std::cout << "Do you want to roll a second die? (y/n): ";
        std::cin >> choice;
        if (choice == 'y') {
            int roll2 = rollDie();
            std::cout << "Rolled a " << roll1 << " and a " << roll2 << " for a total of " << (roll1 + roll2) << "!\n";
            return {roll1, roll2};
        }
    }
    std::cout << "Rolled a " << roll1 << "!\n";
    return {roll1, 0};
}

void displayTriggeredCards(const Player& player, int dieRoll) {
    std::cout << "Cards triggered by dice roll " << dieRoll << ":\n";
    for (const Card& card : player.getCards()) {
        for (int value : card.getTriggerValues()) {
            if (value == dieRoll) {
                std::cout << "Player " << card.getOwnerID() << ": " << card.getColorCode() << card.getName() << COLOR_RESET << " (Roll: " << value << ")\n";
            }
        }
    }
}

void displayPlayerCards(const Player& player) {
    std::cout << "Player " << player.getIdentifier() << "'s cards:\n";
    for (const Card& card : player.getCards()) {
        std::cout << card.getColorCode() << card.getName() << COLOR_RESET << " (Rolls: ";
        for (size_t i = 0; i < card.getTriggerValues().size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << card.getTriggerValues()[i];
        }
        std::cout << ")\n";
    }
}

void displayAvailableCards(const std::vector<Card>& availableCards) {
    std::cout << "Available cards for purchase:\n";
    for (size_t i = 0; i < availableCards.size(); ++i) {
        const Card& card = availableCards[i];
        if (card.getAvailableCopies() > 0) {
            std::cout << i + 1 << ". " << card.getColorCode() << card.getName() << COLOR_RESET 
                      << " (Rolls: ";
            for (size_t j = 0; j < card.getTriggerValues().size(); ++j) {
                if (j > 0) std::cout << ", ";
                std::cout << card.getTriggerValues()[j];
            }
            std::cout << ", Price: " << card.getPrice() << " coins, Available: " << card.getAvailableCopies() << ")\n";
        }
    }
}

void displayAvailableLandmarks(const std::vector<Landmark>& landmarks) {
    std::cout << "Available landmarks for purchase:\n";
    for (size_t i = 0; i < landmarks.size(); ++i) {
        const Landmark& landmark = landmarks[i];
        if (!landmark.isBuilt()) {
            std::cout << i + 1 << ". " << landmark.getName() << " (Price: " << landmark.getPrice() << " coins, Effect: " << landmark.getEffect() << ")\n";
        }
    }
}

void playerTurn(Player& player, std::vector<Card>& availableCards, std::vector<Player*>& allPlayers) {
    std::cout << "Player " << player.getIdentifier() << "'s turn.\n";
    bool extraTurn = false;
    do {
        extraTurn = false;
        std::pair<int, int> rolls = rollDice(player);
        int dieRoll = rolls.first + rolls.second;

        if (player.hasRadioTower) {
            char choice;
            std::cout << "Do you want to reroll? (y/n): ";
            std::cin >> choice;
            if (choice == 'y') {
                rolls = rollDice(player);
                dieRoll = rolls.first + rolls.second;
            }
        }

        displayTriggeredCards(player, dieRoll);

        // Check player's cards to potentially earn coins
        for (const Card& card : player.getCards()) {
            for (int value : card.getTriggerValues()) {
                if (value == dieRoll) {
                    player.addCoins(card.getCoins(allPlayers));
                    break;
                }
            }
        }
        std::cout << "Player " << player.getIdentifier() << " has " << player.getCoins() << " coins.\n";

        // Present options to purchase a card or a landmark
        displayPlayerCards(player);
        displayAvailableCards(availableCards);
        displayAvailableLandmarks(player.getLandmarks());
        
        char choice;
        std::cout << "Do you want to purchase a (c)ard or a (l)andmark? (c/l): ";
        std::cin >> choice;

        if (choice == 'c') {
            std::cout << "Enter the number of the card you wish to purchase: ";
            int cardChoice;
            std::cin >> cardChoice;

            if (cardChoice > 0 && cardChoice <= availableCards.size()) {
                Card& chosenCard = availableCards[cardChoice - 1];
                if (player.getCoins() >= chosenCard.getPrice() && chosenCard.getAvailableCopies() > 0) {
                    if (chosenCard.getTotalCopies() == MAJOR_CARD_TOTAL && player.ownsCard(chosenCard.getName())) {
                        std::cout << "You can only own one copy of " << chosenCard.getName() << ".\n";
                    } else {
                        player.addCard(chosenCard);
                        player.addCoins(-chosenCard.getPrice());
                        std::cout << "Purchased " << chosenCard.getName() << ". Player " << player.getIdentifier() << " now has " << player.getCoins() << " coins.\n";
                        chosenCard.decrementAvailableCopies();
                    }
                } else {
                    std::cout << "Not enough coins or card limit reached.\n";
                }
            } else {
                std::cout << "Invalid card choice.\n";
            }
        } else if (choice == 'l') {
            std::cout << "Enter the number of the landmark you wish to build: ";
            int landmarkChoice;
            std::cin >> landmarkChoice;

            if (landmarkChoice > 0 && landmarkChoice <= player.getLandmarks().size()) {
                if (player.buildLandmark(landmarkChoice - 1)) {
                    std::cout << "Built " << player.getLandmarks()[landmarkChoice - 1].getName() << ". Player " << player.getIdentifier() << " now has " << player.getCoins() << " coins.\n";
                } else {
                    std::cout << "Not enough coins or landmark already built.\n";
                }
            } else {
                std::cout << "Invalid landmark choice.\n";
            }
        }

        // Check if the player has won the game
        if (player.hasBuiltAllLandmarks()) {
            std::cout << "Player " << player.getIdentifier() << " has built all landmarks and wins the game!\n";
            exit(0); // End the game
        }

        if (player.hasAmusementPark && rolls.first == rolls.second) {
            std::cout << "You rolled doubles (" << rolls.first << " and " << rolls.second << ") and get an extra turn!\n";
            extraTurn = true;
        }

    } while (extraTurn);
    clearScreen();
}

int main() {
    srand(static_cast<unsigned int>(time(0)));

    int numPlayers;
    do {
        std::cout << "Enter the number of players (" << MIN_PLAYERS << "-" << MAX_PLAYERS << "): ";
        std::cin >> numPlayers;
    } while (numPlayers < MIN_PLAYERS || numPlayers > MAX_PLAYERS);

    std::vector<Player> players;
    initializePlayers(players, numPlayers);

    // Convert player objects to pointers for passing to card functions
    std::vector<Player*> playerPointers;
    for (Player& player : players) {
        playerPointers.push_back(&player);
    }

    // TODO: Lambda function for a coin function that returns coins equal to the number of copies of "Sum Card" the player owns
    auto sumCardLambda = [](std::vector<Player*>& players, int ownerID) {
        for (Player* p : players) {
            if (p->getIdentifier() == ownerID){
                int count1 = 0;
                for (Card card : p->getCards()){
                    if (card.getName() == "Sum Card"){
                        count1++;
                    }
                }
                return count1 * count1;
            }
        }
        return 0;
    };

    // TODO: Lambda function for a coin function that steals 2 coins from other players
    auto stealCardLambda = [](std::vector<Player*>& players, int ownerID) {
        int totalStolen = 0;
        for (Player* p : players) {
            if (p->getIdentifier() == ownerID)
                continue;
            else {
                bool haveSCard = false;
                for (Card card : p->getCards()){
                    if (card.getName() == "Steal Card"){
                        haveSCard = true;
                    }
                }
                if (!haveSCard) {
                    int availableCoins = p->getCoins();
                    if (availableCoins > 1) {
                        totalStolen += 2;
                        p->removeCoins(2);
                    }
                    else {
                        totalStolen += availableCoins;
                        p->removeCoins(availableCoins);
                    }
                }
            }
        }
        return totalStolen;
    };
    
    // TODO: Initialize available cards for purchase
    std::vector<Card> availableCards = {ConvenienceStore, CheeseFactory, FurnitureFactory, FruitandVegetableMarket, Ranch, Forest, Mine, AppleOrchard, Stadium, TVStation, BusinessCenter};

    while (true) {
        for (Player& player : players) {
            playerTurn(player, availableCards, playerPointers);
        }
    }

    return 0;
}
