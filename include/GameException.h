#ifndef OOP_GAMEEXCEPTION_H
#define OOP_GAMEEXCEPTION_H

#include <stdexcept>
#include <string>

class GameException : public std::runtime_error {
    public:
    explicit GameException(const std::string &message);
};

class ConfigException : public GameException {
    public:
    explicit ConfigException(const std::string &message);
};

class NotEnoufhResourcesException : public GameException {
    public:
    explicit NotEnoufhResourcesException(const std::string &message);
};

class InvalidMoveException : public GameException {
    public:
    explicit InvalidMoveException(const std::string &message);
};

#endif