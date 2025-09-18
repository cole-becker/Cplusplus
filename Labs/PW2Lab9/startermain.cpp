#include "Graph.cpp"
#include <iostream>

void displayMenu() {
    std::cout << "Menu:\n";
    std::cout << "1. Add a new .html node\n";
    std::cout << "2. Add a new .com node\n";
    std::cout << "3. Link new node\n";
    std::cout << "4. Display the graph\n";
    std::cout << "5. Delete a node\n";
    std::cout << "6. Exit\n";
    std::cout << "Enter your choice: ";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <initial_html_file>\n";
        return 1;
    }

    std::string initialFile = argv[1];
    Graph graph(initialFile);
    
    int choice;
    do {
        displayMenu();
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::string htmlFile;
                std::cout << "Enter the name of the .html file to add: ";
                std::cin >> htmlFile;

                graph.addHtmlNode(htmlFile);
                std::cout << ".html file added and parsed.\n";
                break;
            }
            case 2: {
                std::string comLink;
                std::cout << "Enter the .com link to add: ";
                std::cin >> comLink;

                graph.addComNode(comLink);
                std::cout << ".com link added.\n";
                break;
            }
            case 3:
                graph.linkNewNode();
                break;
            case 4:
                std::cout << "Graph Traversal:\n";
                graph.printGraph();
                break;
            case 5: {
                std::string nodeName;
                std::cout << "Enter the name of the node to delete: ";
                std::cin >> nodeName;

                graph.deleteNode(nodeName);
                break;
            }
            case 6:
                std::cout << "Exiting...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6);

    return 0;
}
