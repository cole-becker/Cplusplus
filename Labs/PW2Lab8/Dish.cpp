#include <iostream>
#include <random>

// PreparedIngredient class
class PreparedIngredient {
public:
    std::string name;
    double price;
    PreparedIngredient(std::string name, int preparationTime) : name(name), preparationTime(preparationTime), price(rand() % 10 + 1) {}
    int preparationTime; // in seconds

    // Define the equality operator
    bool operator==(const PreparedIngredient& other) const {
        return name == other.name; // Compare ingredients based on their name
    }
};

// Dish class
class Dish {
public:
    std::string name;
    std::vector<PreparedIngredient> ingredients;
    int preparationTime = 0; // in seconds
    bool cooking = false;
    double price = 0;

    Dish(std::string name, std::initializer_list<PreparedIngredient> ingredientsList = {})
        : name(name), price(0.0) { // Set initial price to 0.0
        for (const auto& ingredient : ingredientsList) {
            ingredients.push_back(ingredient);
            price += ingredient.price;
            preparationTime += ingredient.preparationTime;
        }
    }
    
    // Define the equality operator to compare ingredients
    bool operator==(const Dish& other) const {

        // Check if the number of ingredients in both dishes is the same
        if (ingredients.size() != other.ingredients.size()) {
            return false;  // Different number of ingredients
        }

        // Compare each ingredient in both dishes
        for (size_t i = 0; i < ingredients.size(); ++i) {
            // Use the equality operator of PreparedIngredient to compare each ingredient
            if (!(ingredients[i] == other.ingredients[i])) {
                return false;  // Ingredients differ
            }
        }

        // If all checks pass, the dishes are considered equal
        return true;
    }
    
    //TODO: Declare a Template function Mix to add another dish or a prepared ingredient
    template <typename T>
    void Mix(T item);
    
    //TODO: Declare a Template function MixMultiple to add several dishes or prepared ingredients
    template <typename T>
    void MixMultiple(std::vector<T> items);
    
};

//TODO: Create Specializations of the Mix function
template<>
void Dish::Mix<PreparedIngredient>(PreparedIngredient item) {
    ingredients.push_back(item);
    price += item.price;
    preparationTime += item.preparationTime;
}

template<>
void Dish::Mix<Dish>(Dish Item) {
    for (auto& ingredient : Item.ingredients) {
        ingredients.push_back(ingredient);
        price += ingredient.price;
        preparationTime += ingredient.preparationTime;
    }
}

//TODO: Create the MixMultiple template function
template <typename T>
void Dish::MixMultiple(std::vector<T> items) {
    for (auto& item : items) {
        Mix(item);
    }
}