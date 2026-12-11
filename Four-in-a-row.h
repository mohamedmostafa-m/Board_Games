#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FourInARowBoard : public bgf::Board<char> {
private:
    int lowestRow(int col) const;
    bool checkFour(char sym) const;

public:
    FourInARowBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourInARowUI : public bgf::ConsoleUI<char> {
public:
    FourInARowUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

// AI player using minimax with depth limit
class FourInARowAIPlayer : public bgf::Player<char> {
private:
    int maxDepth;

    int scoreWindow(const std::array<char, 4>& window, char me, char opp) const;
    int evaluate(const FourInARowBoard& b) const;
    int minimax(FourInARowBoard& b, int depth, int alpha, int beta, bool isMax) const;

public:
    FourInARowAIPlayer(std::string name, char symbol, int depth = 6);
    std::optional<bgf::Move<char>> choose_move() override;
};

void run_four_in_a_row_game();