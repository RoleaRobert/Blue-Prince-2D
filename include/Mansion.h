#ifndef OOP_MANSION_H
#define OOP_MANSION_H


#include <random>
#include <string>
#include <vector>
#include "Character.h"
#include "Room.h"

class Mansion {
private:
    int lines;
    int columns;
    Room** grid;
    bool** placed;
    Character player;
    Room startRoom;
    Room finishRoom;
    std::vector<Room> roomDeck;
    std::mt19937 rng;

    void memoryAllocation();
    void memoryDeallocation();
    void initializeDeck(const std::string& configPath);
    void setupStartAndFinish();

    bool isInBounds(int line, int column) const;
    bool canPlace(const Room& room, int line, int column, Direction moveDir) const;
    std::vector<Room>drawOptions(int count = 3);
    bool executeDraft(int targetLine, int targetColumn, Direction moveDir);
    bool move(Direction direction);

public:
    explicit Mansion(const std::string& configPath = "assets/rooms.txt");

    Mansion(const Mansion& other);
    Mansion& operator=(Mansion other);
    ~Mansion();

    void run();

    friend std::ostream& operator<<(std::ostream& out, const Mansion& mansion);

};

#endif
