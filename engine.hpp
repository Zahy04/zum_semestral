#pragma once
#include <string>
#include <vector>
#include <random>
#include <limits>
#include <map>
#include <algorithm>
#include "board.hpp"


struct Node{
    int move;
    int color;
    std::vector<int> untried_moves;
    Node * parent;
    std::vector<Node*> children;

    int visits;
    double wins;

    Node(int m , int c, std::vector<int> possible_moves, Node * p = nullptr): 
        move(m), color(c), untried_moves(possible_moves),  parent(p), visits(0), wins(0.0){}

    ~Node() {
        for (Node* child : children) {
            delete child;
        }
    }    
    
    bool isExpanded() const {
        return untried_moves.empty();
    }


    Node* expand(Board& current_board_state, int next_player_color) {
        int move_to_try = untried_moves.back();
        untried_moves.pop_back();

        Board next_board = current_board_state;
        next_board.makeMove(move_to_try, next_player_color);
     
        std::vector<int> next_legal_moves = next_board.getNonEyeMoves(-next_player_color);

        Node* child = new Node(move_to_try, next_player_color, next_legal_moves, this);
        children.push_back(child);

        return child;
    }

    Node* getBestUCBChild(float exploration_constant = 0.8f) const {
        Node* best_child = nullptr;
        float best_score = -std::numeric_limits<float>::infinity();

        for (Node* child : children) {

            if (child->visits == 0) return child;

            float win_rate = child->wins / child->visits;
            float exploration_term = exploration_constant * std::sqrt(std::log(this->visits) / child->visits);
            
            float ucb_score = win_rate + exploration_term;

            if (ucb_score > best_score) {
                best_score = ucb_score;
                best_child = child;
            }
        }
        return best_child;
    }
};


class Engine {
private:
    Node * root;
    Board board;
    std::mt19937 rng;

    void advanceTree(int played_move) {
        if (root == nullptr) return;

        Node* new_root = nullptr;
        
        for (auto it = root->children.begin(); it != root->children.end(); ++it) {
            if ((*it)->move == played_move) {
                new_root = *it;
                root->children.erase(it); 
                break;
            }
        }
        delete root;

        if (new_root != nullptr) {
            root = new_root;
            root->parent = nullptr; 
        } else root = nullptr;
    }
public:
    Engine() : root(nullptr) , board() 
    {
        std::random_device rd;
        rng = std::mt19937(rd());
    }
    ~Engine(){
        delete root;
    }

    void clearBoard() {
        board = Board();
        delete root;
        root = nullptr;
    }



    bool play(int color, int row, int col) {
        int move_index = (row == -1 && col == -1) ? -1 : (9 * row + col);

        bool success = board.makeMove(move_index, color);
        if (success) advanceTree(move_index);
        return success;
    }

int playRandomRollout(Board simulation_board, int current_color) {
        int passes = 0;
        int moves_played = 0;
        const int MAX_MOVES = 20;

        std::uniform_int_distribution<int> dist(0, 80);

        while (passes < 2 && moves_played < MAX_MOVES) {
            int chosen_move = -1;


            for (int i = 0; i < 15; ++i) {
                int rand_idx = dist(rng);
                

                if (simulation_board.isEmpty(rand_idx) && 
                    !simulation_board.isEye(rand_idx, current_color) && 
                    simulation_board.isLegal(rand_idx, current_color)) {
                    
                    chosen_move = rand_idx;
                    break;
                }
            }

            if (chosen_move == -1) {
                for (int i = 0; i < 81; ++i) {
                    if (simulation_board.isEmpty(i) && 
                        !simulation_board.isEye(i, current_color) && 
                        simulation_board.isLegal(i, current_color)) {
                        
                        chosen_move = i;
                        break;
                    }
                }
            }

            if (chosen_move == -1) {
                passes++;
            } else {
                passes = 0;
            }

            simulation_board.makeMove(chosen_move, current_color);
            current_color = -current_color;
            moves_played++;
        }
        float final_score = simulation_board.eval();

        final_score -= 6.5;

        if (final_score > 0) return 1;
        if (final_score < 0) return -1;
        return 0;
    }

    int MCTS(Board actual_board, int color, int iter_count){
        if (root == nullptr) {
            std::vector<int> initial_moves = actual_board.getNonEyeMoves(color);
            root = new Node(-1, -color, initial_moves);
        }

        for (int i = 0; i < iter_count; i++){
            Node *current = root;
            Board simulation_board = actual_board;

            // 1. SELECTION
            while(current->isExpanded() && !current->children.empty()){
                current = current->getBestUCBChild();
                simulation_board.makeMove(current->move, current->color);
            }

            // 2. EXPANSION
            if (!current->isExpanded()){
                int nextcolor = -current->color;
                current = current->expand(simulation_board, nextcolor); 
                simulation_board.makeMove(current->move, current->color);
            }

            // 3. SIMULATION

            int result_color = playRandomRollout(simulation_board, -current->color);

            // 4. BACK PROPAGATION
            while (current != nullptr){ 
                current->visits += 1;
                
                if (result_color == 0) {
                    current->wins += 0.5f;
                } else if (current->color == result_color) {
                    current->wins += 1.0f;
                }
                
                current = current->parent;
            }
        }

        int best_move = -1;
        int most_visits = -1;
        for (const auto & child : root->children){
            if (child->visits > most_visits){
                most_visits = child->visits;
                best_move = child->move;
            }
        }
        return best_move;
    }

    std::string genMove(int color) {
        int bestMoveIndex = -1;
        
        std::vector<int> possible_moves = board.getNonEyeMoves(color);


        if (possible_moves.size() == 1) {
            bestMoveIndex = possible_moves[0];
        } 
        else {
            bestMoveIndex = MCTS(board, color, 300'000);  
        }
        
        if (bestMoveIndex == -1) {
            advanceTree(-1);
            return "PASS";
        }
        
        int row = bestMoveIndex / 9;
        int col = bestMoveIndex % 9;

        char colChar = static_cast<char>('A' + col);
        if (colChar >= 'I') colChar++; 

        std::string coord = colChar + std::to_string(row + 1);
        board.makeMove(bestMoveIndex, color);
        advanceTree(bestMoveIndex);
        
        return coord;
    }
};