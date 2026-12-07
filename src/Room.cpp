#include <cstddef>
#include <utility>
#include "Room.h"

Direction oppDirection(Direction dir) {
    return static_cast<Direction>((static_cast<int>(dir) + 2) % 4);
}

Room::Room(std::string name,
                char symbol,
                int diamondPrice,
                std::array<bool, 4> doors,
                int bonusDiamonds,
                int bonusSteps,
                int bonusKeys,
                bool antechamber)
        : name(std::move(name)),
        symbol(symbol),
        diamondPrice(diamondPrice),
        doors(doors),
        bonusDiamonds(bonusDiamonds),
        bonusSteps(bonusSteps),
        bonusKeys(bonusKeys),
        visited(false),
        antechamber(antechamber){}

void Room::rotate90() {
    bool temp = doors[3];
    doors[3] = doors[2];
    doors[2] = doors[1];
    doors[1] = doors[0];
    doors[0] = temp;
}

bool Room::hasDoor(Direction dir) const {
    return doors[static_cast<std::size_t>(dir)];
}

const std::string& Room::getName() const {return name;}
char Room::getSymbol() const {return symbol;}
int Room::getDiamondPrice() const {return diamondPrice;}
bool Room::isVisited() const {return visited;}
bool Room::isAntechamber() const {return antechamber;}

void Room::applyBonus(Resources& res) {
    if (visited) {
        return;
    }
    visited = true;
    if (bonusSteps > 0) res.gainSteps(bonusSteps);
    if (bonusKeys > 0) res.gainKeys(bonusKeys);
    if (bonusDiamonds > 0) res.gainDiamonds(bonusDiamonds);
}

std::ostream& operator << (std::ostream& out, const Room& room) {
    out << room.getName() << "(" << room.symbol << ")"
        << " Price: " << room.diamondPrice << " Diamonds "
        <<  "Doors: "
        << (room.hasDoor(Direction::North) ? 'N' : '-')
        << (room.hasDoor(Direction::East) ? "E" : "-")
        << (room.hasDoor(Direction::South) ? 'S' : '-')
        << (room.hasDoor(Direction::West) ? 'W' : '-');

    if (room.bonusSteps > 0 || room.bonusDiamonds > 0 || room.bonusKeys > 0) {
        out << "Bonus: +  " << room.bonusSteps << " Steps + " << room.bonusDiamonds << " Diamonds + " << room.bonusKeys << " Keys";
    }
    if (room.isVisited()) {
        out << "Visited";
    }

    return out;
}