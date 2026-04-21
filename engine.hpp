#pragma once
#include <string>
#include <vector>
#include "board.hpp"

class Engine {
private:
    Board board;

public:
    Engine() : board() {}

    void clearBoard() {
        board = Board();
    }

    bool play(int color, int row, int col) {
        return board.makeMove(9 * row + col, color);
    }

    double eval(const Board& test_board, int my_color) {
        double score = test_board.getScore();
        return my_color == 1 ? score : -score ; 
    }

    std::string genMove(int color) {
    std::vector<int> moves = board.getLegalMoves(color); 
    
    if (moves.empty()) {
        return "pass";
    }
    int bestMoveIndex = moves[0];
    // Výpočet souřadnic
    int row = bestMoveIndex / 9;
    int col = bestMoveIndex % 9;

    char colChar = static_cast<char>('A' + col);
    
    if (colChar >= 'I') colChar++; 

    std::string coord = colChar + std::to_string(row + 1);
    board.makeMove(bestMoveIndex, color);
    return coord;
}
};