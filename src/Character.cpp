#include <utility>
#include "Character.h"

Character::Character(std::string name, int line, int colum, const Resources& res)
         : name(std::move(name)), line(line), column(colum), res(res) {}

int Character::getLine() const {return line;}
int Character::getColumn() const {return column;}

Resources& Character::getResource() {return res;}
const Resources& Character::getResource() const {return res;}

void Character::setPosition(int newLine, int newColumn) {
    line = newLine;
    column = newColumn;
}

std::ostream& operator<<(std::ostream& out, const Character& mc) {
    out << "Character: " << mc.name << " at position " << mc.line << ", " << mc.column << std::endl << mc.getResource();
    return out;
}