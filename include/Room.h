#ifndef OOP_ROOM_H
#define OOP_ROOM_H

#include <iostream>
#include <array>
#include <string>
#include "Resources.h"

enum class Direction {
    North = 0,
    East = 1,
    South = 2,
    West = 3
};

Direction oppDirection(Direction dir);

class Room {
private:
    std::string name;
    char symbol;
    int diamondPrice;
    std::array<bool, 4> doors;
    int bonusDiamonds;
    int bonusSteps;
    int bonusKeys;
    bool visited;
    bool antechamber;

public:
    explicit Room(std::string name = "Empty",
            char symbol = ' ',
            int diamondPrice = 0,
            std::array<bool, 4> doors = {false, false, false, false},
            int bonusDiamonds = 0,
            int bonusSteps = 0,
            int bonusKeys = 0,
            bool antechamber = false);

    void rotate90();
    bool hasDoor(Direction dir) const;

    const std::string& getName() const;
    char getSymbol() const;
    int getDiamondPrice() const;
    bool isAntechamber() const;
    bool isVisited() const;

    void applyBonus(Resources& res);

    friend std::ostream& operator<< (std::ostream &out, const Room &room);

};

#endif