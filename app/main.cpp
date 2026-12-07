#include <exception>
#include <iostream>
#include "GameException.h"
#include "Mansion.h"

int main() {
    try {
        Mansion mansion("assets/rooms.txt");
        mansion.run();
    }catch (const GameException& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }catch (std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}