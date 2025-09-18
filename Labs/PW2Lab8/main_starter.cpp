#include "utils.cpp"
#include "invalid_order.cpp"
#include "overcooked_exception.cpp"

// Main simulation function
int main() {
    srand(static_cast<unsigned int>(time(NULL)));
    int seconds = 0;
    
    //TODO: Uncomment this code when you have implemented the FoodOrderQueue
    FoodOrderQueue<Dish> dishRequests;
    FoodOrderQueue<PreparedIngredient> ingredientRequests;

    //TODO: Uncomment this code when you have implemented the addRandomItem function
    addRandomItem(ingredientRequests, dishRequests);
    addRandomItem(ingredientRequests, dishRequests);
    addRandomItem(ingredientRequests, dishRequests);
    
    std::vector<PreparedIngredient> kitchenIngredients;
    std::vector<Dish> kitchenDishes;
    
    double profit = 0.0;
    double targetProfit = 100.0; // Target profit to reach
    int nextDishNumber = 1;

    // Simulation loop
    while (profit < targetProfit) {
        std::cout << "*****\nCurrent Profit: $" << profit << std::endl;;
        std::cout << "Current Food Order Status:\n";
        
        //TODO: Print out the requested ingredients and dishes
        std::cout << "Required Dishes:\n";
        dishRequests.printQueue();
        std::cout << "Required Ingredients:\n";
        ingredientRequests.printQueue();

        std::cout << "In the Kitchen:\n";
        std::cout << "Ingredients Prepared:\n";
        for (const auto& ingredient : kitchenIngredients) {
            std::cout << " - " << ingredient.name << std::endl;
        }
        std::cout << "Dishes Prepared:\n";
        for (auto& dish : kitchenDishes) {
            std::cout << (dish.cooking ? "(Cooking) " : "") << dish.name << ", ";
            std::cout << "Ingredients:";
            for (auto& ingredient : dish.ingredients){
                std::cout << " " << ingredient.name;
            }
            std::cout << ", Time Left: " << dish.preparationTime << std::endl;
        }
        
        std::cout << "Time: 12:" << (seconds / 60 < 10 ? "0" : "") << seconds / 60 << ":" << (seconds % 60 < 10 ? "0" : "") << seconds % 60 << std::endl;
        std::cout << "Choose action: 1) Prepare, 2) Mix, 3) Cook, 4) Serve: ";
        int choice;
        std::cin >> choice;
        switch (choice) {
            case 1: { // Gather one of the 5 ingredients
                std::cout << "Available ingredients to prepare:\n";
                for (int i = 0; i < ingredients.size(); i++) {
                    std::cout << i + 1 << ") " << ingredients[i] << "\n";
                }
                int ingChoice;
                std::cout << "Enter index of ingredient to prepare:\n";
                std::cin >> ingChoice;
                --ingChoice;  // Adjust for zero-based index
                try{
                    PreparedIngredient newIngredient(ingredients.at(ingChoice), ingredientPrepTimes[ingChoice]);
                    kitchenIngredients.push_back(newIngredient);
                    break;
                }
                catch(std::out_of_range& e){
                    std::cout << "Error: Out of bounds!" << std::endl;
                    break;
                }
            }
            case 2: { // Mix prepared ingredients into a dish
                Dish newDish("Dish #"+std::to_string(nextDishNumber++));
                std::vector<PreparedIngredient> selectedIngredients;
                std::vector<Dish> selectedDishes;
                int ingIndex; int dishIndex;
                while (true) {
                    std::cout << "Would you like to add an Ingredient (1) or a Dish (2), or stop (-1)?\n";
                    int mix_choice;
                    std::cin >> mix_choice;
                    if (mix_choice == 1){
                        std::cout << "Select an ingredient to add:\n";
                        int ingIndex = getIndexOfIngredient(kitchenIngredients);
                        selectedIngredients.push_back(kitchenIngredients.at(ingIndex));
                        kitchenIngredients.erase(kitchenIngredients.begin() + ingIndex);                
                    }
                    else if (mix_choice == 2){
                        std::cout << "Select a Dish to add:\n";
                        int dishIndex = getIndexOfDish(kitchenDishes);
                        selectedDishes.push_back(kitchenDishes.at(dishIndex));
                        
                        //if one of the mixed dishes is cooking, so is the new one
                        newDish.cooking = newDish.cooking || kitchenDishes.at(dishIndex).cooking; 
                        
                        kitchenDishes.erase(kitchenDishes.begin() + dishIndex);
                    }
                    else{
                        //TODO: Uncomment this code when you have implemented MixMultiple
                        if (!selectedIngredients.empty()) {
                            newDish.MixMultiple(selectedIngredients);
                        }
                        if (!selectedDishes.empty()) {
                            newDish.MixMultiple(selectedDishes);
                        }
                        kitchenDishes.push_back(newDish);
                        break;
                    }
                }
                break;
            }
            case 3: { // Start cooking a prepared dish
                if (!kitchenDishes.empty()) {
                    std::cout << "Select a dish to start cooking:\n";
                    int index = getIndexOfDish(kitchenDishes);
                    if (index < kitchenDishes.size()) {
                        kitchenDishes[index].cooking = true;
                    }
                } else {
                    std::cout << "No dishes prepared to cook.\n";
                }
                break;
            }
            case 4: { // Serve a prepared dish or ingredient
                std::cout << "Choose an option to serve:\n1) Serve a dish\n2) Serve an ingredient\n";
                int serveChoice;
                std::cin >> serveChoice;
                switch (serveChoice) {
                    case 1: { // Serve a dish
                        std::cout << "Select a dish to serve:\n";
                        int dishIndex = getIndexOfDish(kitchenDishes);
                        double price;
                        try{ 
                            if(dishIndex > kitchenDishes.size()){
                                throw std::out_of_range("Error: Out of bounds!");
                            }
                            else{
                                //TODO: Remove the first instance of the dish from the requests and get its price
                                price = dishRequests.removeFirstInstance(kitchenDishes[dishIndex]);
                                if (price != -1){
                                    profit += price;
                                    kitchenDishes.erase(kitchenDishes.begin() + dishIndex);                
                                    std::cout << "Dish served. Gained $" << price << std::endl;
                                } else {
                                    profit -= 5;
                                    throw invalid_order("Failed! Dish is not in the Queue! | -5$");
                                    
                                }
                                break;
                            }
                        }
                        catch(invalid_order& e){
                            std::cout << e.what() << std::endl;
                        }
                    }
                    case 2: { // Serve an ingredient
                        std::cout << "Select an ingredient to serve:\n";
                        int ingredientIndex = getIndexOfIngredient(kitchenIngredients);
                        double price;
                        try {
                            if(ingredientIndex > kitchenIngredients.size()){
                                throw std::out_of_range("Error: Out of bounds!");
                            }
                            else{
                            //TODO: Remove the first instance of the ingredients from the requests and get its price
                            price = ingredientRequests.removeFirstInstance(kitchenIngredients[ingredientIndex]);
                            if (price != -1){
                                profit += kitchenIngredients.at(ingredientIndex).price;
                                kitchenIngredients.erase(kitchenIngredients.begin() + ingredientIndex);
                                std::cout << "Ingredient served. Gained $" << price << std::endl;
                            } else {
                                profit -= 5;
                                throw invalid_order("Failed! Dish is not in the Queue! | -5$");
                            }
                            break;
                            }
                        }
                        catch(invalid_order& e){
                            std::cout << e.what() << std::endl;
                        }
                    }
                    default:
                        std::cout << "Invalid choice, please select a valid option.\n";
                        break;
                }
                break;
            }
            default:
                std::cout << "Invalid choice, please select a valid option.\n";
                break;
        }

        seconds += 5;
        if (seconds % 20 == 0) {
            //TODO: Uncomment when the function is complete
            addRandomItem(ingredientRequests, dishRequests);
        }
        for (auto& dish : kitchenDishes) {
            if (dish.cooking) {
                dish.preparationTime -= 5;
                try{
                if (dish.preparationTime < 0) {
                    throw overcooked_exception("Overcooked dish.");
                    dish.cooking = false;
                }
                }
                catch(overcooked_exception& e){
                    int dishIndex = getIndexOfDish(kitchenDishes);
                    kitchenDishes.erase(kitchenDishes.begin() + dishIndex);
                    std::cout << e.what() << std::endl;
                }
            }
        }
    }

    std::cout << "Congratulations! You've made enough profit: $" << profit << std::endl;
    return 0;
}