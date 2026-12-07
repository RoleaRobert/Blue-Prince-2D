#ifndef OOP_CHARACTER_H
#define OOP_CHARACTER_H

#include <iostream>
#include <string>
#include "Resources.h"

class Character {
private:
    std::string name;
    int line;
    int column;
    Resources res;

public:
    explicit Character(std::string name = "", int line = 0, int column = 0, const Resources& res = Resources());

    int getLine() const;
    int getColumn() const;
    Resources& getResource();
    const Resources& getResource() const;

    void setPosition(int newLine, int newColumn);

    friend std::ostream& operator<<(std::ostream& out, const Character& mc);
};

#endif