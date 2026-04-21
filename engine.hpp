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
        if (row == -1 && col == -1) {
        return board.makeMove(-1, color);
        }
        return board.makeMove(9 * row + col, color);
    }

    double eval(const Board& test_board, int my_color) {
        double score = test_board.getScore();
        return my_color == 1 ? score : -score ; 
    }

    std::string genMove(int color) {
    std::vector<int> moves = board.getLegalMoves(color); 
    std::vector<int> no_eye_moves;
    for (const auto & move : moves) if (!board.isEye(move, color)) no_eye_moves.push_back(move);
    if (moves.empty()) {
        return "PASS";
    }
    int bestMoveIndex = no_eye_moves[0];
    // Výpočet souřadnic
    if (bestMoveIndex == -1) return "PASS";
    int row = bestMoveIndex / 9;
    int col = bestMoveIndex % 9;

    char colChar = static_cast<char>('A' + col);
    
    if (colChar >= 'I') colChar++; 

    std::string coord = colChar + std::to_string(row + 1);
    board.makeMove(bestMoveIndex, color);
    return coord;
}
};