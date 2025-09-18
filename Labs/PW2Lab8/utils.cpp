#include "Dish.cpp"
#include "FoodOrderQueue.cpp"

std::vector<std::string> ingredients = {"Tomato", "Onion", "Noodles", "Fish", "Bok Choy"};
std::vector<int> ingredientPrepTimes = {20,30,60,15,45};
std::vector<Dish> menu = {
    Dish("Tomato Soup", {PreparedIngredient("Tomato", 20), PreparedIngredient("Tomato", 20), PreparedIngredient("Tomato", 20)}),
    Dish("Onion Soup", {PreparedIngredient("Onion", 30), PreparedIngredient("Onion", 30), PreparedIngredient("Onion", 30)}),
    Dish("Hot Pot", {PreparedIngredient("Noodles", 60), PreparedIngredient("Fish", 15), PreparedIngredient("Bok Choy", 45)})
};

// TODO: Write a function to add random items to FoodOrderQueues
void addRandomItem(FoodOrderQueue<PreparedIngredient>& ingredientRequests, FoodOrderQueue<Dish>& dishRequests) {

    // Randomly choose to add either a dish or an ingredient
    if (rand() % 4 == 0) { //ratio of 3 dishes to 1 ingredient on average
        int index = rand()%ingredients.size();
        //TODO: enqueue a random ingredient to the ingredientRequests
        ingredientRequests.enqueue(PreparedIngredient(ingredients[index], ingredientPrepTimes[index]));
    } else {
        //TODO: enqueue a random dish to the dishRequests
        int index = rand()%menu.size();
        dishRequests.enqueue(menu[index]);
    }
}


int getIndexOfDish(std::vector<Dish> kitchenDishes){
    int dishIndex;
    std::cout << "Available dishes:\n";
    for (int i = 0; i < kitchenDishes.size(); ++i) {
        std::cout << i+1 << ") " << kitchenDishes[i].name << "\n";
    }
    std::cout << "Choose a Dish:\n";
    std::cin >> dishIndex; // Adjust for zero-based index
    return dishIndex-1;
}

int getIndexOfIngredient(std::vector<PreparedIngredient> kitchenIngredients){
    if (kitchenIngredients.size() == 0) return -2; //-1 minus 1 to exit loop
    int ingIndex;
    std::cout << "Available Ingredients:\n";
    for (int i = 0; i < kitchenIngredients.size(); ++i) {
        std::cout << i+1 << ") " << kitchenIngredients[i].name << "\n";
    }
    std::cout << "Choose an Ingredient:\n";
    std::cin >> ingIndex; // Adjust for zero-based index
    return ingIndex-1;
}