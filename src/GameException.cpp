#include "GameException.h"

GameException::GameException(const std::string &message) : std::runtime_error(message) {}

ConfigException::ConfigException(const std::string &message)
    :GameException("Configuration error: " + message) {}

NotEnoufhResourcesException::NotEnoufhResourcesException(const std::string &message)
    :GameException("Not enough resources: " + message) {}

InvalidMoveException::InvalidMoveException(const std::string &message)
    :GameException("Invalid move: " + message) {}