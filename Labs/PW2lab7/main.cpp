#include "World.h"
#include "Player.h"
#include "Plains.h"
#include "Scout.h"
#include "Jetpack.h"
#include "Quicksand.h"
#include "Mine.h"
#include "Collector.h"
#include "stoneMiner.h"
#include <vector>
#include <iostream>

int main() {
    World world;
    int numberOfPlayers;
    std::vector<Player> players;

    std::cout << "Enter the number of players (2-4): ";
    std::cin >> numberOfPlayers;
    if (numberOfPlayers < 2 || numberOfPlayers > 4) {
        std::cerr << "Invalid number of players. Exiting game.\n";
        return 1;
    }

    // Initialize players and their scouts
    for (int i = 0; i < numberOfPlayers; i++) {
        Player player;
        // TODO: Create a Scout and add it to the player's units
        Scout* scout = new Scout;
        player.addUnit(scout);
        
        Jetpack* jetpack = new Jetpack;
        player.addUnit(jetpack);
        
        Mine* mine = new Mine;

        world.placeBuilding (mine, i);
        player.addBuilding(mine);
        
        Collector* collector = new Collector;
        player.addTechnology(collector);

        // TODO: placeUnitRandomly in the world
        world.placeUnitRandomly(scout, i);
        world.placeUnitRandomly(jetpack, i);
        players.push_back(player);
    }

    // Main game loop
    char userChoice = 'n'; // Default choice to start the game
    while (userChoice != 'y') {
        for (int i = 0; i < numberOfPlayers; i++) {
            
            //TODO: For each unit the player owns, activate that unit
            //tip: You may need to pass a reference to the world and the player number
            
            vector<Unit*> test = players[i].getUnits();
            for (auto* unit: test) {
                unit->Action(i, world);
            }
            std::vector<Technology*> playerTechnologies = players[i].getTechnologies();
            for (auto* tech : playerTechnologies) {
                if (tech->getName() == "Collector" && tech->isResearched()){
                    char d;
                    cout << "Would you like to buy a stoneMiner for 3 stone? Y/y or N/n :";
                    cin >> d;
                    
                    if (d == 'y' || d == 'Y') {
                        if (players[i].getStone() > 2) {
                            players[i].setStone(players[i].getStone() - 3);
                            stoneMiner* sm = new stoneMiner;
                            players[i].addUnit(sm);
                            world.placeUnitRandomly(sm, i);
                        }
                    }
                }
                
                if (!tech->isResearched()) {
                    std::cout << "Do you want to research " << tech->getName() << "? (y/n): ";
                    char choice;
                    std::cin >> choice;
                    if (choice == 'y' || choice == 'Y') {
                        if (players[i].getStone() > 4) {
                            players[i].setStone(players[i].getStone() - 5);
                            players[i].researchTechnology(tech);                       
                        }
                        
                        else{
                            cout << "Not enough stone." << endl;
                        }
                        cout << "You have " << players[i].getStone() << " stone." << endl;
                    } 
                }
            }
        }


        // Display the world map with units after each round
        world.displayMap();
        
        for (int i = 0; i < numberOfPlayers; i++) {
            std::vector<Building*> playerBuildings = players[i].getBuildings();
                for (auto* building : playerBuildings) {
                    building->activate(players[i]);
                }
        }

        // Ask the user if they want to continue or quit the game
        std::cout << "Do you want to quit the game? (y/n): ";
        std::cin >> userChoice;
        if(userChoice == 'y' || userChoice == 'Y') {
            break; // Exit the game loop
        }
    
    }
    
    return 0;
}
