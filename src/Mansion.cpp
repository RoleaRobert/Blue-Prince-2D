#include <algorithm>
#include <cctype>
#include <cstddef>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include "GameException.h"
#include "Mansion.h"

void Mansion::memoryAllocation() {
    grid = new Room*[static_cast<std::size_t>(lines)];
    placed = new bool*[static_cast<std::size_t>(lines)];
    for (int i = 0; i < lines; ++i) {
        grid[i] = new Room[static_cast<std::size_t>(columns)];
        placed[i] = new bool[static_cast<std::size_t>(columns)]{false};
    }
}

void Mansion::memoryDeallocation() {
    if (grid != nullptr ) {
        for (int i = 0; i < lines; ++i) {
            delete[] grid[i];
            delete[] placed[i];
        }
        delete[] grid;
        delete[] placed;
        grid = nullptr;
        placed = nullptr;
    }
}

void Mansion::initializeDeck(const std::string& configPath) {
    std::ifstream file(configPath);
    if (!file.is_open()) {
        throw ConfigException("Could not open" + configPath);
    }

    roomDeck.clear();
    bool hasSize = false;
    bool hasPlayer = false;
    bool hasStart = false;
    bool hasFinish = false;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        std::istringstream iss(line);
        std::string type;

        if (!(iss >> type)) {
            continue;
        }
        if (type == "SIZE") {
            int fileLines = 0;
            int fileColumn = 0;
            if (iss >> fileLines >> fileColumn && fileLines >= 3 && fileColumn >= 3) {
                lines = fileLines;
                columns = fileColumn;
                hasSize = true;
            }
            continue;
        }
        if (type == "PLAYER") {
            int playerSteps = 0;
            int playerKeys = 0;
            int playerGold = 0;
            int playerDiamonds = 0;
            if (iss >> playerSteps >> playerKeys >> playerGold >> playerDiamonds ) {
                std::string playerName;
                std::getline(iss >> std::ws, playerName);
                if (!playerName.empty()) {
                    player = Character(playerName, 0, 0, Resources(playerSteps, playerKeys, playerGold, playerDiamonds));
                    hasPlayer = true;
                }
            }
            continue;
        }

        char symbol = ' ';
        int price = 0;
        int dirN = 0, dirE = 0, dirS = 0, dirW = 0;
        int bonusDiamonds = 0, bonusSteps = 0, bonusKeys = 0;

        if (!(iss >> symbol >> price >> dirN >> dirE >> dirS >> dirW >> bonusDiamonds >> bonusSteps >> bonusKeys)) {
            continue;
        }

        std::string roomName;
        std::getline(iss >> std::ws, roomName);
        if (roomName.empty()) {
            continue;
        }

        const std::array<bool, 4> doors = {dirN != 0, dirE != 0, dirS != 0, dirW != 0};
        if (type == "START") {
            startRoom = Room(roomName, symbol, price, doors, bonusDiamonds, bonusSteps, bonusKeys, false);
            hasStart = true;
        }else if (type == "FINISH") {
            finishRoom = Room(roomName, symbol, price, doors, bonusDiamonds, bonusSteps, bonusKeys, true);
            hasFinish = true;
        }else if (type == "DECK") {
            roomDeck.emplace_back(roomName, symbol, price, doors, bonusDiamonds, bonusSteps, bonusKeys, false);
        }
    }

    if (!hasSize || !hasPlayer || !hasStart || !hasFinish || roomDeck.empty()) {
        throw ConfigException("File" + configPath +  "incomplete");
    }
}

void Mansion::setupStartAndFinish() {
    const int startLine = lines - 1;
    const int startColumn = columns / 2;
    player.setPosition(startLine, startColumn);

    grid[startLine][startColumn] = startRoom;
    grid[startLine][startColumn].applyBonus(player.getResource());
    placed[startLine][startColumn] = true;

    int endLine = 0;
    int endColumn = columns / 2;
    grid[endLine][endColumn] = finishRoom;
    placed[endLine][endColumn] = true;
}

Mansion::Mansion(const std::string& configPath)
    :lines(0),
    columns(0),
    grid(nullptr),
    placed(nullptr),
    player(),
    rng(std::random_device{}()) {
    initializeDeck(configPath);
    memoryAllocation();
    setupStartAndFinish();
}

Mansion::Mansion(const Mansion& other)
    :lines(other.lines),
    columns(other.columns),
    grid(nullptr),
    placed(nullptr),
    player(other.player),
    roomDeck(other.roomDeck),
    rng(other.rng) {
    memoryAllocation();
    for (int i = 0; i < lines; ++i) {
        for (int j = 0; j < columns; ++j) {
            grid[i][j] = other.grid[i][j];
            placed[i][j] = other.placed[i][j];
        }
    }
}

Mansion& Mansion::operator=(Mansion other) {
    std::swap(lines, other.lines);
    std::swap(columns, other.columns);
    std::swap(grid, other.grid);
    std::swap(placed, other.placed);
    std::swap(player, other.player);
    std::swap(roomDeck, other.roomDeck);
    std::swap(rng, other.rng);
    return* this;
}

Mansion::~Mansion() {
    memoryDeallocation();
}

bool Mansion::isInBounds(int line, int column) const {
    return line >= 0 && line < lines && column >= 0 && column < columns;
}

bool Mansion::canPlace(const Room& room, int line, int column, Direction moveDir) const {
    if (!room.hasDoor(oppDirection(moveDir))) {
        return false;
    }
    if (line == 0 && room.hasDoor(Direction::North)) return false;
    if (line == lines - 1 && room.hasDoor(Direction::South)) return false;
    if (column == 0 && room.hasDoor(Direction::West)) return false;
    if (column == columns - 1 && room.hasDoor(Direction::East)) return false;
    return true;
}

std::vector<Room>Mansion::drawOptions(int count) {
    std::vector<Room> deckCopy = roomDeck;
    std::shuffle(deckCopy.begin(), deckCopy.end(), rng);
    if (count > 0 && static_cast<std::size_t>(count) < deckCopy.size()) {
        deckCopy.resize(static_cast<std::size_t>(count));
    }
    return deckCopy;
}

bool Mansion::executeDraft(int targetLine, int targetColumn, Direction moveDir) {
    std::vector<Room> options = drawOptions(3);

    while (true) {
        std::cout << "\n--- CHOOSE A ROOM ---\n";
        for (size_t i = 0; i < options.size(); ++i) {
            bool valid = canPlace(options[i], targetLine, targetColumn, moveDir);
            std::cout << (i + 1) << ". " << options[i] << (valid ? " FITS " : " NEEDS ROTATION ") << std::endl;
        }
        std::cout << "Pick a room, 'r' to rotate options, '0' to cancel" << std::endl;

        char choice;
        if (!(std::cin >> choice)) {return false;}
        if (choice == '0') {return false;}

        if (std::tolower(static_cast<unsigned char>(choice)) == 'r') {
            for (auto& room : options) {
                room.rotate90();
            }
            continue;
        }
        if (choice >= '1' && choice <= '3') {
            const std::size_t index = static_cast<std::size_t>(choice - '1');
            Room selectedRoom = options[index];

            try{
                if (!canPlace(selectedRoom, targetLine, targetColumn, moveDir)) {
                    throw InvalidMoveException ("Doors do not align or face outwards! Use 'r' to rotate. ");
                    continue;
                }
                if (!player.getResource().useDiamonds(selectedRoom.getDiamondPrice())) {
                    throw InvalidMoveException("Not enough diamonds for this room! ");
                    continue;
                }

                grid[targetLine][targetColumn] = selectedRoom;
                placed[targetLine][targetColumn] = true;
                return true;
            }
            catch (const GameException& e) {
                std::cout << e.what() << std::endl;
            }
        }
    }
}

void Mansion::move(Direction dir) {
    int currentLine = player.getLine();
    int currentColumn = player.getColumn();

    if (!grid[currentLine][currentColumn].hasDoor(dir)) {
        throw InvalidMoveException("Door is facing a wall! ");
    }
    const int dirLine[] = { -1, 0, 1, 0 };
    const int dirColumn[] = { 0, 1, 0, -1 };
    const int newLine = currentLine + dirLine[static_cast<std::size_t>(dir)];
    const int newColumn = currentColumn + dirColumn[static_cast<std::size_t>(dir)];

    if (!isInBounds(newLine, newColumn)) {
        throw InvalidMoveException("You cannot exit the mansion! ");
    }
    if (!placed[newLine][newColumn]) {
        if (!executeDraft(newLine, newColumn, dir)) {
            return;
        }
        player.getResource().gainGold(1);
    } else if (!grid[newLine][newColumn].hasDoor(oppDirection(dir))) {
            throw InvalidMoveException("The adjacent room has a wall on this side! ");
        }
    if (!player.getResource().useSteps(1)) {
        throw NotEnoufhResourcesException("No steps remaining! ");
    }

    player.setPosition(newLine, newColumn);
    grid[newLine][newColumn].applyBonus(player.getResource());
    std::cout << "Entered: " <<  grid[newLine][newColumn] << std::endl;
}

void Mansion::run() {
    const Mansion initialBlueprint(*this);

    std::cout << "Goal: Reach the Antechamber [A] starting from the Entrance Hall [I]!" << std::endl;

    char command;
    while (true) {
        std::cout << std::endl << *this << std::endl;
        std::cout << player << std::endl;

        int line = player.getLine();
        int column = player.getColumn();

        if (grid[line][column].isAntechamber()) {
            std::cout << "\nCONGRATULATIONS! You reached the Antechamber!" << std::endl;
            break;
        }
        if (player.getResource().getSteps() <= 0) {
            std::cout << "\nYou ran out of steps! The day has ended." << std::endl;
            break;
        }
        std::cout << "Comands: W/A/S/D = move, N = reset day, Q = quit" << std::endl;
        if (!(std::cin >> command)) {
            break;
        }

        command = static_cast<char>(std::tolower(static_cast<unsigned char>(command)));
        if (command == 'q') {
            std::cout << "Game over!" << std::endl;
            break;
        }
        if (command == 'n') {
            *this = initialBlueprint;
            std::cout << " The mansion has been reset for a new day!" << std::endl;
            continue;
        }
        try {
            switch (command) {
                case 'w' : move(Direction::North); break;
                case 'd' : move(Direction::East); break;
                case 's' : move(Direction::South); break;
                case 'a' : move(Direction::West); break;
                default: std::cout << "Unknown command!" << std::endl; break;
            }
        }
        catch (GameException& e) {
            std::cout << e.what() << std::endl;
        }
    }
}

std::ostream& operator<< (std::ostream& out, const Mansion& mansion) {
    for (int i = 0; i < mansion.lines; ++i) {
        for (int j = 0; j < mansion.columns; ++j) {
            if (!mansion.placed[i][j]) {
                out << "  .  ";
            } else {
                out << (mansion.grid[i][j].hasDoor(Direction::North) ? "+- -+" : "+---+");
            }
        }
        out << std::endl;

        for (int j = 0; j < mansion.columns; ++j) {
            if (!mansion.placed[i][j]) {
                out << "  .  ";
            } else {
                char left = mansion.grid[i][j].hasDoor(Direction::West) ? ' ' : '|';
                char right = mansion.grid[i][j].hasDoor(Direction::East) ? ' ' : '|';
                char center = (i == mansion.player.getLine() && j == mansion.player.getColumn()) ? '@' : mansion.grid[i][j].getSymbol();
                out << left << " " << center << " " << right;
            }
        }
        out <<std::endl;

        for (int j = 0; j < mansion.columns; ++j) {
            if (!mansion.placed[i][j]) {
                out << "  .  ";
            } else {
                out << (mansion.grid[i][j].hasDoor(Direction::South) ? "+- -+" : "+---+");
            }
        }
        out << std::endl;
    }
    return out;
}