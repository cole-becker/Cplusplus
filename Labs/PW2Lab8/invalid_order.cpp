#include <exception>
#include <cstring>

class invalid_order : public std::exception {
private:
    const char* message;

public:
    invalid_order(const char* msg) : message(msg) {}

    const char* what() const noexcept override {
        return message;
    }
};