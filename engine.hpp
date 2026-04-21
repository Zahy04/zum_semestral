#pragma once
#include <string>
#include <vector>
#include <random>
#include <limits>
#include <map>
#include <algorithm>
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

    double minimax(Board node, int depth, bool isMaximizingPlayer, double alpha, double beta, int current_turn_color, int engine_color) {
        if (depth == 3) return node.eval(engine_color);
        
        if (isMaximizingPlayer) {
            double best_val = -std::numeric_limits<double>::infinity();
            std::vector<int> next_moves = node.getNonEyeMoves(current_turn_color);

            for (const auto& move : next_moves) {

                Board board_copy = node;
                board_copy.makeMove(move, current_turn_color);
                
                double val = minimax(board_copy, depth + 1, false, alpha, beta, -current_turn_color, engine_color);

                if (val > best_val) best_val = val;
                
                alpha = std::max(alpha, best_val);
                if (beta <= alpha) break;
            }
            return best_val;
        } 
        else {
            double best_val = std::numeric_limits<double>::infinity();
            std::vector<int> next_moves = node.getNonEyeMoves(current_turn_color);
            for (const auto& move : next_moves) {
                Board board_copy = node;
                board_copy.makeMove(move, current_turn_color);
                
                double val = minimax(board_copy, depth + 1, true, alpha, beta, -current_turn_color, engine_color);
                
                if (val < best_val) best_val = val;
                
                beta = std::min(beta, best_val);
                if (beta <= alpha) break;

            }
            return best_val;
        }
    }

    std::string genMove(int color) {
        std::vector<int> no_eye_moves = board.getNonEyeMoves(color);
        int bestMoveIndex = -1;
        double bestEval = -std::numeric_limits<double>::infinity();

        for (const auto& move : no_eye_moves) {
            Board board_copy = board;
            board_copy.makeMove(move, color);
            
            double new_eval = minimax(
                board_copy, 
                0, 
                false, 
                -std::numeric_limits<double>::infinity(), 
                std::numeric_limits<double>::infinity(), 
                -color,
                color 
            );
            
            if (new_eval > bestEval) {
                bestEval = new_eval;
                bestMoveIndex = move;
            }
        }
        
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