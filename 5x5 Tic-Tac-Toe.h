#pragma once

#include "BoardGame_Framework.h"
#include <vector>
#include <string>
#include <array>
#include <memory>
#include <optional>

class FiveByFiveBoard : public bgf::Board<char> {
public:
    FiveByFiveBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    int count_three_in_a_row(char sym) const;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FiveByFiveUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

void run_5x5_game();

// --- Smart AI (Bonus) ---
class FiveByFiveAIPlayer : public bgf::Player<char> {
private:
    int max_depth;
    int evaluate(const FiveByFiveBoard& b) const;
    int minimax(FiveByFiveBoard& b, int depth, int alpha, int beta, bool is_max) const;

public:
    FiveByFiveAIPlayer(std::string name, char symbol, int depth = 3);
    std::optional<bgf::Move<char>> choose_move() override;
};