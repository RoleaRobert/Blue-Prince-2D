#include "Resources.h"

Resources::Resources(int steps, int keys, int gold, int diamonds) : steps(steps), keys(keys), gold(gold), diamonds(diamonds) {}

int Resources::getSteps() const { return steps; }
int Resources::getKeys() const { return keys; }
int Resources::getGold() const { return gold; }
int Resources::getDiamonds() const { return diamonds; }

bool Resources::useSteps(int amount) {
    if (steps < amount) {
        return false;
    }
    steps -= amount;
    return true;
}
void Resources::gainSteps(int amount) { steps += amount; }

bool Resources::useDiamonds(int amount) {
    if (diamonds < amount) {
        return false;
    }
    diamonds -= amount;
    return true;
}
void Resources::gainDiamonds(int amount) { diamonds += amount; }

void Resources::gainKeys(int amount) { keys += amount; }
void Resources::gainGold(int amount) { gold += amount; }

std::ostream &operator<<(std::ostream &out, const Resources &res) {
    out << "Steps "<< res.getSteps() << " Keys " << res.getKeys() << " Gold " << res.getGold() << " Diamonds " << res.getDiamonds();
    return out;
}