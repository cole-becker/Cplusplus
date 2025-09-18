#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Card {
//TODO - Complete this class!
    public:
        Card(int cardValue){
            value = cardValue;
            tokens = 0;
        }
        
        void operator+(int num){
            tokens += num;
        }

        void operator-(int num){
            tokens -= num;
        }

        friend int getValue(const Card& card);
        friend int getTokens(const Card& card);
        friend void addToken(Card& card);
        friend void removeToken(Card& card);

    private:
        int tokens;
        int value;
};

//TODO - Complete the following functions!

int getValue(const Card& card) {return card.value;}

int getTokens(const Card& card) {return card.tokens;}

void addToken(Card& card){card.tokens += 1;}

void removeToken(Card& card){card.tokens -= 1;}

void shuffleDeck(vector<Card>& deck) {
    int deckSize = deck.size();
    for (int i = 0; i < deckSize; ++i) {
        int randomIndex = rand() % deckSize; 
        swap(deck[i], deck[randomIndex]);        
    }
}

bool compareCards(const Card& card1, const Card& card2) {
    return getValue(card1) < getValue(card2);
}

class Player {
//TODO - Complete this class!
    public:
        int tokens;     
        vector<Card> playerCards;
        
        void collectCard(Card card){
            playerCards.push_back(card);
            sort(playerCards.begin(), playerCards.end(), compareCards);
        }
    
        Player(){tokens = 0;}
    
        void operator+(int num){tokens += num;}
        void operator-(int num){tokens -= num;}
    
        int calculateScore() {
            if (playerCards.empty()) return tokens;
                int score = 0;
                int previousCardValue = getValue(playerCards[0]);
                score += previousCardValue; 

                for (int i = 1; i < playerCards.size(); i++) {
                    int currentCardValue = getValue(playerCards[i]);

                    if (currentCardValue != previousCardValue + 1) {
                        score += currentCardValue;
                    }
                    
                    previousCardValue = currentCardValue;
                }
            return score - tokens;
        }
};

//TODO - Complete the following functions!

int getTokens(const Player& player){return player.tokens;}

void addToken(Player& player, int amount){player.tokens += amount;}

void removeToken(Player& player){player.tokens -= 1;}

void displayGameState(const vector<Player>& players){
    int j = 1;
    for(const Player& player : players){
        cout << "Player " << j << "'s Collected Cards: ";
        for (const Card& card : player.playerCards){
            cout << "[" << getValue(card) << "]";
        }
        cout << endl;
        j++;
    }
}

int getScore(Player player){
    return player.calculateScore();
}

void declareWinner(const vector<Player>& players){
    int l = 1;
    int minScore = getScore(players[0]);
    int winner = 1;
    
    for (const Player& player : players){
        cout << "Player " << l << " Score: " << getScore(player) << endl;
        l++;
    }
    
    for (int i = 1; i < players.size(); i++){
        if (getScore(players[i]) < minScore){
            minScore = getScore(players[i]);
            winner = i+1;
        }
    }
    cout << "The Winner is Player " << winner << "!" << endl;
}

//*****************************************************
//DO NOT MODIFY ANY CODE BELOW THIS
//*****************************************************

int main() {
    vector<Card> deck;
    for (int value = 3; value <= 35; value++) {
        deck.push_back(Card(value));
    }

    shuffleDeck(deck);

    // Remove 9 cards at random
    srand(static_cast<unsigned int>(time(nullptr)));
    for (int i = 0; i < 9; i++) {
        int randomIndex = rand() % deck.size();
        deck.erase(deck.begin() + randomIndex);
    }

    // Initialize players
    int player_count = 4;
    vector<Player> players(player_count);
    for (int i = 0; i < player_count; i++){
        players[i] + 11;
    }
    int currentPlayerIndex = 0;

    // Display initial game state
    displayGameState(players);

    // Game loop
    while (!deck.empty()) {
        bool taken = false;
        Card currentCard = deck.back();
        deck.pop_back();

        cout << "New Card: [" << getValue(currentCard) << "]" << endl;
        while (!taken) {
            if (getTokens(players[currentPlayerIndex]) == 0) {
                cout << "Player " << currentPlayerIndex + 1 << " has no tokens left!" << endl;
                players[currentPlayerIndex].collectCard(currentCard);
                cout << "Collected " << getValue(currentCard) << ".\n";
                taken = true;
            } else {
                string choice;
                cout << "Do you want to take the card? (y/n): ";
                cout << "(You have " << getTokens(players[currentPlayerIndex]) << " tokens left.) ";
                cin >> choice;

                if (choice == "n" || choice == "N") {
                    currentCard + 1; // Add a token to the card
                    players[currentPlayerIndex] - 1; // Remove a token from the player

                    // Pass the card to the next player
                    currentPlayerIndex = (currentPlayerIndex + 1) % players.size();
                    cout << "No Thanks! " << getValue(currentCard) << " passed to player " << currentPlayerIndex + 1 << "." << endl;
                    cout << "It has " << getTokens(currentCard) << " tokens on it." << endl;
                } else {
                    players[currentPlayerIndex].collectCard(currentCard);
                    cout << "Collected " << getValue(currentCard) << ".\n";
                    taken = true;
                }
            }
        }

        // Display updated game state
        displayGameState(players);
    }

    // After the game loop, declare the winner
    declareWinner(players);

    return 0;
}
