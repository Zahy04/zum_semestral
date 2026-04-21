#pragma once
#include <string>
#include <set>
#include "engine.hpp"

class Gtp {
private:
    Engine engine;
    std::set<std::string> known_commands;

    int charToCol(char c);

public:
    Gtp();
    void loop();
};