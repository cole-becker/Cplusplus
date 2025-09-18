#include <iostream>
#include <vector>
using namespace std;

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

auto shoppingMallLambda = [](std::vector<Player*>& players, int ownerID) {
    for (Player* p : players) {
        if (p->getIdentifier() == ownerID) {
            for (Landmark l: p->getLandmarks()){
                if (l.getName() == "Shopping Mall")
                    return 1;
            }
        }
    }
    return 0;
};

auto cardLambda = [](std::vector<Player*>& players, int ownerID, int increase, std::string name, std::string name2) {
    int count = 0;
    for (Player* p : players) {
        if (p->getIdentifier() == ownerID) {
            for (Card c: p->getCards()){
                if (c.getName() == name || c.getName() == name2){
                    count += increase;
                }
            }
        }
    }
    return count;
};

auto stealLambda = [](std::vector<Player*>& players, int ownerID, int num) {
    if (num == 1){
        int stolenCount = 0;
        std::cout << "Who would you like to steal from?" << std::endl;
        int i = 1;
        int choice;
        for (Player* p : players){   
            std::cout << i << ". " << p->getIdentifier() << std::endl;
            i++;
        }
        std::cin >> choice;
        choice -= 1;
        int coins = players[choice]->getCoins();
        if (coins >= 5) {
            players[choice]->removeCoins(5);
            stolenCount = 5;
        }
        
        else{
            players[choice]->removeCoins(coins);
            stolenCount = coins;
        }
        return stolenCount;
    }
    else{
        for (Player* p : players){
            if (p->getIdentifier() == ownerID){
                std::cout << "What card would you like to trade?" << std::endl;
                int i = 1;
                int choice;
                vector<Card> p1 = p->getCards();
                for (Card c : p1){
                    std::cout << i << ". " << c.getName() << std::endl;
                    i++;
                }
                std::cin >> choice;
                std::cout << "Choose another player." << std::endl;
                int i2 = 1;
                int choice2;
                for (Player* p : players){   
                    std::cout << i2 << ". " << p->getIdentifier() << std::endl;
                    i++;
                }
                std::cin >> choice2;
                std::cout << "Choose one of their cards." << std::endl;
                int i3 = 1;
                int choice3;
                vector<Card> p2 = players[choice2-1]->getCards();
                for (Card c : p2){
                    std::cout << i3 << ". " << c.getName() << std::endl;
                }
                std::cin >> choice3;
                if (p2[choice3-1].getColor() != Card::PURPLE) {
                    p2[choice3-1].setOwnerID(ownerID);
                }
            }
        }
        return 0;
    }
};

Card WheatField("Wheat Field", {1}, 1, Card::BLUE, 0, 0, [](std::vector<Player*> players, int ownerID){ return 1; });

Card Ranch("Ranch", {2}, 1, Card::BLUE, 0, 6, [](std::vector<Player*> players, int ownerID){ return 1; });

Card Bakery("Bakery", {2,3}, 1, Card::GREEN, 0, 0, [](std::vector<Player*> players, int ownerID){ return (1 + shoppingMallLambda(players, ownerID)); });

Card ConvenienceStore("Convenience Store", {4}, 2, Card::GREEN, 0, 6, [](std::vector<Player*> players, int ownerID){ return (3 + shoppingMallLambda(players,ownerID)); });

Card Forest("Forest", {5}, 3, Card::BLUE, 0, 6, [](std::vector<Player*> players, int ownerID){ return 1; });

Card Stadium("Stadium", {6}, 6, Card::PURPLE, 0, 4, [](std::vector<Player*> players, int ownerID){ return stealCardLambda(players, ownerID); });

Card TVStation("TV Station", {6}, 7, Card::PURPLE, 0, 4, [](std::vector<Player*> players, int ownerID){ return stealLambda(players, ownerID, 1); });

Card BusinessCenter("Business Center", {6}, 8, Card::PURPLE, 0, 4, [](std::vector<Player*> players, int ownerID){ return 1; });

Card CheeseFactory("Cheese Factory", {7}, 5, Card::GREEN, 0, 6, [](std::vector<Player*> players, int ownerID){ return cardLambda(players, ownerID, 3, "Ranch", ""); });

Card FurnitureFactory("Furniture Factory", {8}, 3, Card::GREEN, 0, 6, [](std::vector<Player*> players, int ownerID){ return cardLambda(players, ownerID, 3, "Forest", "Mine"); });

Card Mine("Mine", {9}, 6, Card::BLUE, 0, 6, [](std::vector<Player*> players, int ownerID){ return 5; });

Card AppleOrchard("Apple Orchard", {10}, 3, Card::BLUE, 0, 6, [](std::vector<Player*> players, int ownerID){ return 3; });

Card FruitandVegetableMarket("Fruit and Vegetable Market", {11,12}, 2, Card::GREEN, 0, 6, [](std::vector<Player*> players, int ownerID){ return cardLambda(players, ownerID, 2, "Wheat Field", "Apple Orchard"); });