#pragma once
#include <string>
#include <vector>
#include <random>
#include "board.hpp"

class Engine {
private:
    Board board;
    std::mt19937 rng;
public:
    Engine() : board() 
    {
        std::random_device rd;
        rng = std::mt19937(rd());
    }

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
    std::uniform_int_distribution<int> dist(0, no_eye_moves.size() - 1);
    int random_index = dist(rng);
    if (random_index == int(moves.size() - 1)) return "PASS";
    int bestMoveIndex = moves[random_index];
    
    int row = bestMoveIndex / 9;
    int col = bestMoveIndex % 9;

    char colChar = static_cast<char>('A' + col);
    
    if (colChar >= 'I') colChar++; 

    std::string coord = colChar + std::to_string(row + 1);
    board.makeMove(bestMoveIndex, color);
    return coord;
}
};