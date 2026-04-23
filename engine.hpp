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

    double minimax(const Board & node, int depth, bool isMaximizingPlayer, double alpha, double beta, int current_turn_color, int engine_color, int max_depth) {
        if (depth == max_depth) return node.eval(engine_color);
        std::vector<int> next_moves = node.getNonEyeMoves(current_turn_color);

        int opponent = -current_turn_color;

        auto quickScore = [&](int move) {
            int score = 0;
            std::vector<int> neighbors = node.getNeighbors(move); 
            for (int n : neighbors) {
                if (node.getStone(n) == opponent) score += 10;
                else if (node.getStone(n) == current_turn_color) score += 2;
            }
            return score;
        };

        std::sort(next_moves.begin(), next_moves.end(), [&](int a, int b) {
            return quickScore(a) > quickScore(b);
        });

        if (next_moves.size() > 25) {
            next_moves.resize(25); 
        }
        if (isMaximizingPlayer) {
            double best_val = -std::numeric_limits<double>::infinity();

            for (const auto& move : next_moves) {

                Board board_copy = node;
                board_copy.makeMove(move, current_turn_color);
                
                double val = minimax(board_copy, depth + 1, false, alpha, beta, -current_turn_color, engine_color, max_depth);

                if (val > best_val) best_val = val;
                
                alpha = std::max(alpha, best_val);
                if (beta <= alpha) break;
            }
            return best_val;
        } 
        else {
            double best_val = std::numeric_limits<double>::infinity();
            for (const auto& move : next_moves) {
                Board board_copy = node;
                board_copy.makeMove(move, current_turn_color);
                
                double val = minimax(board_copy, depth + 1, true, alpha, beta, -current_turn_color, engine_color, max_depth);
                
                if (val < best_val) best_val = val;
                
                beta = std::min(beta, best_val);
                if (beta <= alpha) break;

            }
            return best_val;
        }
    }
    int calculateDynamicDepth(int empty_spots) {
        if (empty_spots == 0) return 1; 
        if (empty_spots == 1) return 1;
        float target_nodes = 1.0f * 81*80*79*78*77;
        // calculated_depth log(512000, n)
        float calculated_depth = std::log(target_nodes) / std::log(empty_spots);
        int depth = int(calculated_depth);
        if (depth % 2 == 0) depth--;
    return std::max(5, depth); 
    }



    std::string genMove(int color) {
        int opponent = -color; 
        std::vector<int> no_eye_moves = board.getNonEyeMoves(color);
        if (no_eye_moves.size() == 1) return "PASS";
        
        std::vector<std::pair<int, int>> scored_moves;
        scored_moves.reserve(no_eye_moves.size());
        for (int move : no_eye_moves) {
            int score = 0;
            std::vector<int> neighbors = board.getNeighbors(move); 
            for (int n : neighbors) {
                if (board.getStone(n) == opponent) score += 10;
                else if (board.getStone(n) == color) score += 2;
            }
            scored_moves.push_back({move, score});
        }
        std::sort(scored_moves.begin(), scored_moves.end(), [](const auto& a, const auto& b) {
            return a.second > b.second;
        });
        no_eye_moves.clear();
        for (const auto& sm : scored_moves) {
            no_eye_moves.push_back(sm.first);
        }

        if (no_eye_moves.size() > 25) no_eye_moves.resize(25); 

        int bestMoveIndex = -1;
        double bestEval = -std::numeric_limits<double>::infinity();

        double alpha = -std::numeric_limits<double>::infinity();
        double beta = std::numeric_limits<double>::infinity();
        int dynamic_depth = calculateDynamicDepth(no_eye_moves.size());

        for (const auto& move : no_eye_moves) {
            Board board_copy = board;
            board_copy.makeMove(move, color);
            
            double new_eval = minimax(
                board_copy, 
                0, 
                false, 
                alpha,
                beta, 
                -color,
                color,
                dynamic_depth
            );
            
            if (new_eval > bestEval) {
                bestEval = new_eval;
                bestMoveIndex = move;
            }
            alpha = std::max(alpha, bestEval);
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