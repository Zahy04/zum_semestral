#pragma once
#include <string>
#include "board.hpp"

class Engine {
private:
    Board board;
public:
    Engine();
    
    void clearBoard(int size){
        board = Board();
    }
    bool play(int color, int row, int col){

    }
    double eval(const Board& test_board, int my_color){

    }
    std::string genMove(int color){
    }
};