//TODO: Create a FoodOrderQueue template class for dishes and ingredients
//Required methods: enqueue, removeFirstInstance, isEmpty

template <typename T>
class FoodOrderQueue {
    public:
        std::vector<T> Queue;
    
        void enqueue(T item){
            Queue.push_back(item);
        }
    
        double removeFirstInstance(T item){
            for (auto it = Queue.begin(); it != Queue.end(); ++it) {
                if (*it == item) {  
                    double price = it->price;  
                    Queue.erase(it);  
                    return price;  
                }
            }
            return -1; 
        }
    
        bool isEmpty(){
            return Queue.empty();
        }
    
        void printQueue() {
            if (this->isEmpty()){
                std::cout << " - None" << std::endl;
            }
            else{
                for (const auto& item : Queue) {
                    std::cout << " - " << item.name + "  ";
                }
                std::cout << std::endl;
            }
        }
};