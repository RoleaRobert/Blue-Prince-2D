#ifndef OOP_RESOURCES_H
#define OOP_RESOURCES_H

#include <iostream>

class Resources {
private:
    int steps;
    int keys;
    int gold;
    int diamonds;

public:
    explicit Resources(int steps = 0, int keys = 0, int gold = 0, int diamonds = 0);

    int getSteps() const;
    int getKeys() const;
    int getGold() const;
    int getDiamonds() const;

    bool useSteps(int amount = 1);
    void gainSteps(int amount);

    bool useDiamonds(int amount);
    void gainDiamonds(int amount);

    void gainKeys(int amount);

    void gainGold(int amount);

    friend std::ostream &operator<<(std::ostream &out, const Resources &res);
};

#endif
