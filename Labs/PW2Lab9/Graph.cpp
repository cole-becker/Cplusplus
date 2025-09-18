#include <vector>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <sstream>

class Node {
    public:
        std::string data;
        std::vector<Node*> links;
    
        Node(const std::string& data) : data(data) {}
    
        void addLink(Node* node) {
            if (std::find(links.begin(), links.end(), node) == links.end()) {
                links.push_back(node);
            }
        }
    
        void removeLink(Node* n){
            links.erase(std::remove(links.begin(), links.end(), n), links.end());
        }
};

class Graph {
    protected:
        std::vector<Node*> nodes;
    public:
        Node* CreateNodeIfNotExists(const std::string& data) {
            for (Node* node : nodes) {
                if (node->data == data) {
                    return node;
                }
            }
            Node* newNode = new Node(data);
            nodes.push_back(newNode);
            return newNode;
        }
        
        Graph(const std::string& initialFile) {
            Node* root = CreateNodeIfNotExists(initialFile);
            parseFileForLinks(root);
        }
    
        void dfsTraversal(Node* node, int depth) {
            for (int i = 0; i < depth; i++) {
                std::cout << "\t";
            }

            std::cout << node->data << std::endl;


            for (Node* link : node->links) {
                dfsTraversal(link, depth + 1);
            }
        }
        
        void printGraph() {
            if (!nodes.empty()) {
                dfsTraversal(nodes[0], 0);
            }
        }
    
        void parseFileForLinks(Node* currentNode) {
            std::ifstream file(currentNode->data);
            
            std::string line;
            while (std::getline(file, line)) {
                int pos = 0;
                while ((pos = line.find("href=\"", pos)) != std::string::npos) {
                    pos += 6;
                    int endPos = line.find('"', pos);
                    
                    if (endPos == std::string::npos){
                        continue;
                    }
                    std::string link = line.substr(pos, endPos - pos);
                    Node* newNode = CreateNodeIfNotExists(link);
                    currentNode->addLink(newNode);
                    
                    if (link.find(".html") != std::string::npos) {
                    parseFileForLinks(newNode);
                    }
                    pos = endPos;
                }
            }
        }
    
        void addComNode(const std::string& url) {
            CreateNodeIfNotExists(url);
        }
    
        void addHtmlNode(const std::string& filename) {
            Node* newNode = CreateNodeIfNotExists(filename);
            parseFileForLinks(newNode);
        }
    
        void deleteRecursive(Node* node) {
            for (Node* n : nodes) {
                n->removeLink(node);
            }

            for (Node* link : node->links) {
                deleteRecursive(link);
            }
            delete node;
        }
    
        void deleteNode(const std::string& nodeName) {
            if (nodes.empty()) {
                std::cout << "Graph is empty. No nodes to delete.\n";
                return;
            }

            Node* nodeToDelete = nullptr;
            for (Node* node : nodes) {
                if (node->data == nodeName) {
                    nodeToDelete = node;
                    break;
                }
            }

            if (nodeToDelete == nullptr) {
                std::cout << "Node not found.\n";
                return;
            }

            nodes.erase(std::remove(nodes.begin(), nodes.end(), nodeToDelete), nodes.end());
            deleteRecursive(nodeToDelete);

            std::cout << "Node and its links deleted successfully.\n";
        }
    
        void linkNewNode() {
            if (nodes.empty()) {
                std::cout << "Graph is empty. No nodes to link.\n";
                return;
            }

            std::cout << "Select a node to link a new node to:\n";
            for (int i = 0; i < nodes.size(); ++i) {
                std::cout << i + 1 << ". " << nodes[i]->data << std::endl;
            }

            int choice;
            std::cout << "Enter the number of the node: ";
            std::cin >> choice;

            if (choice < 1 || choice > nodes.size()) {
                std::cout << "Invalid choice. No node linked.\n";
                return;
            }

            Node* selectedNode = nodes[choice - 1];

            std::string newNodeData;
            std::cout << "Enter the name of the new node to link: ";
            std::cin >> newNodeData;

            Node* newNode = CreateNodeIfNotExists(newNodeData);
            selectedNode->addLink(newNode);
            std::cout << "New node linked successfully.\n";
        }

};