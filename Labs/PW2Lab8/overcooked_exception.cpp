#include <exception>
#include <cstring>

class overcooked_exception : public std::exception {
private:
    const char* message;

public:
    overcooked_exception(const char* msg) : message(msg) {}

    const char* what() const noexcept override {
        return message;
    }
};