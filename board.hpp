#pragma once
#include <vector>
#include <array>
#include <cstdint>
#include <cstring>
#include <stdexcept>


class Board {
public:
    static constexpr int SIZE = 9; 
    static constexpr int AREA = 81;
    static constexpr int PASS_MOVE = -1;

    static constexpr int8_t EMPTY = 0;
    static constexpr int8_t BLACK = 1;
    static constexpr int8_t WHITE = -1;

private:
    std::array<int8_t, AREA> board;
    int ko_point;
    int captured_black;
    int captured_white;

    bool isValid(int index) const { return index >= 0 && index < AREA; }
    



    int removeGroup(int start_index, int8_t player) {
        std::vector<int> stack = {start_index};
        std::array<bool, AREA> visited = {false};
        visited[start_index] = true;
        int removed = 0;

        while (!stack.empty()) {
            int current = stack.back();
            stack.pop_back();
            board[current] = EMPTY;
            removed++;

            for (int neighbor : getNeighbors(current)) {
                if (board[neighbor] == player && !visited[neighbor]) {
                    visited[neighbor] = true;
                    stack.push_back(neighbor);
                }
            }
        }
        return removed;
    }

public:

    Board() : ko_point(-1), captured_black(0), captured_white(0) {
        board.fill(EMPTY);
    }

    Board(const Board& other) = default;


    int getStone(int index) const {
        return index >= 1 && index <= 81 ? board[index] : 0;
    }

    std::vector<int> getNeighbors(int index) const {
        std::vector<int> neighbors;
        neighbors.reserve(4);
        int x = index % SIZE;
        int y = index / SIZE;
        if (x > 0) neighbors.push_back(index - 1);
        if (x < SIZE - 1) neighbors.push_back(index + 1);
        if (y > 0) neighbors.push_back(index - SIZE);
        if (y < SIZE - 1) neighbors.push_back(index + SIZE);
        return neighbors;
    }


    // Pomocná metoda pro hledání svobod a spojených kamenů (Flood-fill) BFS
    bool hasLiberties(int start_index, int8_t player, std::array<bool, AREA>& visited) const {
        std::vector<int> stack = {start_index};
        visited[start_index] = true;

        while (!stack.empty()) {
            int current = stack.back();
            stack.pop_back();

            for (int neighbor : getNeighbors(current)) {
                if (board[neighbor] == EMPTY) return true;
                if (board[neighbor] == player && !visited[neighbor]) {
                    visited[neighbor] = true;
                    stack.push_back(neighbor);
                }
            }
        }
        return false;
    }

    int empty_spots() const {
        int counter = 0;
        for (const auto & cell : board) if (cell == EMPTY) counter ++;
        return counter;
    }


    bool isLegal(int move, int8_t player) const {
        if (move == PASS_MOVE) return true;
        if (!isValid(move) || board[move] != EMPTY) return false;
        if (move == ko_point) return false;

        Board tempBoard = *this;
        tempBoard.board[move] = player;
        

        std::array<bool, AREA> visited = {false};
        if (!tempBoard.hasLiberties(move, player, visited)) {

            int8_t opponent = -player;
            bool captures_something = false;
            
            for (int neighbor : getNeighbors(move)) {
                if (tempBoard.board[neighbor] == opponent) {
                    std::array<bool, AREA> opp_visited = {false};
                    if (!tempBoard.hasLiberties(neighbor, opponent, opp_visited)) {
                        captures_something = true;
                        break;
                    }
                }
            }
            if (!captures_something) return false; // Je to sebevražda
        }
        return true;
    }

    bool makeMove(int move, int8_t player) {
        if (!isLegal(move, player)) return false;

        if (move == PASS_MOVE) {
            ko_point = -1; // Pass ruší Ko
            return true;
        }

        board[move] = player;
        int8_t opponent = -player;
        int stones_captured_this_turn = 0;
        int last_captured_index = -1;

        // 1. Zkontroluj zajetí soupeřových kamenů
        for (int neighbor : getNeighbors(move)) {
            if (board[neighbor] == opponent) {
                std::array<bool, AREA> visited = {false};
                if (!hasLiberties(neighbor, opponent, visited)) {
                    int removed = removeGroup(neighbor, opponent);
                    stones_captured_this_turn += removed;
                    if (removed == 1) last_captured_index = neighbor;
                }
            }
        }

        if (player == BLACK) captured_white += stones_captured_this_turn;
        else captured_black += stones_captured_this_turn;

        // 2. Nastavení Ko pravidla
        if (stones_captured_this_turn == 1) {
            std::array<bool, AREA> visited = {false};
            if (!hasLiberties(move, player, visited)) {
                ko_point = last_captured_index;
            } else {
                 ko_point = -1;
            }
            ko_point = last_captured_index; 
        } else {
            ko_point = -1;
        }

        return true;
    }

    std::vector<int> getLegalMoves(int8_t player) const {
        std::vector<int> legal_moves;
        legal_moves.reserve(AREA + 1); // 81 + Pass
        
        for (int i = 0; i < AREA; ++i) {
            if (isLegal(i, player)) {
                legal_moves.push_back(i);
            }
        }
        legal_moves.push_back(PASS_MOVE);
        return legal_moves;
    }

    // Area Scoring (Tromp-Taylor).
    float getScore() const {
        float black_score = 0;
        float white_score = 0;
        std::array<bool, AREA> evaluated = {false};

        for (int i = 0; i < AREA; ++i) {
            if (board[i] == BLACK) black_score += 1.0f;
            else if (board[i] == WHITE) white_score += 1.0f;
            else if (board[i] == EMPTY && !evaluated[i]) {
                // Zjisti, komu patří prázdné území
                std::vector<int> stack = {i};
                std::vector<int> region;
                evaluated[i] = true;
                
                bool touches_black = false;
                bool touches_white = false;

                while (!stack.empty()) {
                    int current = stack.back();
                    stack.pop_back();
                    region.push_back(current);

                    for (int neighbor : getNeighbors(current)) {
                        if (board[neighbor] == BLACK) touches_black = true;
                        else if (board[neighbor] == WHITE) touches_white = true;
                        else if (board[neighbor] == EMPTY && !evaluated[neighbor]) {
                            evaluated[neighbor] = true;
                            stack.push_back(neighbor);
                        }
                    }
                }

                if (touches_black && !touches_white) black_score += region.size();
                else if (touches_white && !touches_black) white_score += region.size();
                // Pokud se dotýká obou, je to neutrální (seki nebo nedohrané)
            }
        }
        return black_score - white_score; 
    }

    // 3 vrstvy: [Moje kameny, Soupeřovy kameny, Legální tahy]
    std::vector<float> toTensor(int8_t current_player) const {
        std::vector<float> tensor(AREA * 3, 0.0f);
        int8_t opponent = -current_player;

        for (int i = 0; i < AREA; ++i) {
            if (board[i] == current_player) {
                tensor[i] = 1.0f; // Vrstva 1
            } else if (board[i] == opponent) {
                tensor[AREA + i] = 1.0f; // Vrstva 2
            }
            
            // Vrstva 3: Kde můžu hrát
            if (isLegal(i, current_player)) {
                tensor[(AREA * 2) + i] = 1.0f;
            }
        }
        return tensor;
    }

    bool isEye(int move, int8_t player) const {
        if (move == PASS_MOVE || board[move] != EMPTY) return false;

        int x = move % SIZE;
        int y = move / SIZE;

        for (int neighbor : getNeighbors(move)) {
            if (board[neighbor] != player) return false;
        }

        int opponent_diagonals = 0;
        int off_board_edges = 0;

        if (x == 0 || x == SIZE - 1) off_board_edges++;
        if (y == 0 || y == SIZE - 1) off_board_edges++;

        int dx[] = {-1, 1, -1, 1};
        int dy[] = {-1, -1, 1, 1};

        for (int i = 0; i < 4; ++i) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            
            if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
                if (board[ny * SIZE + nx] == -player) {
                    opponent_diagonals++;
                }
            }
        }

        if (off_board_edges > 0) {
            return opponent_diagonals == 0;
        } else {
            return opponent_diagonals <= 1;
        }
    }

    std::vector<int> getNonEyeMoves(int color) const{
        std::vector<int> moves = getLegalMoves(color); 
        std::vector<int> no_eye_moves;
        for (const auto & move : moves) if (!isEye(move, color)) no_eye_moves.push_back(move);
        return no_eye_moves;
    }

    float eval(int8_t current_player) const {
        float score = 0.0f;
        const float STONE_WEIGHT = 10.0f;
        const float TERRITORY_WEIGHT = 2.0f; 
        const float LIBERTY_WEIGHT = 0.5f;  

        for (int i = 0; i < AREA; ++i) {
            if (board[i] == BLACK) {
                score += STONE_WEIGHT;
            } 
            else if (board[i] == WHITE) {
                score -= STONE_WEIGHT;
            } 
            else { 
                int black_neighbors = 0;
                int white_neighbors = 0;

                for (int n : getNeighbors(i)) {
                    if (board[n] == BLACK) {
                        black_neighbors++;
                    } else if (board[n] == WHITE) {
                        white_neighbors++;
                    }
                }

                if (black_neighbors > 0 && white_neighbors == 0) {
                    score += TERRITORY_WEIGHT;
                } else if (white_neighbors > 0 && black_neighbors == 0) {
                    score -= TERRITORY_WEIGHT;
                }

                score += (black_neighbors * LIBERTY_WEIGHT);
                score -= (white_neighbors * LIBERTY_WEIGHT);
            }
        }

        score += (captured_white * STONE_WEIGHT);
        score -= (captured_black * STONE_WEIGHT);

        return (current_player == BLACK) ? score : -score;
    }
};