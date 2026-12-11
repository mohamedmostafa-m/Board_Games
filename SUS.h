#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class SUSBoard : public bgf::Board<char> {
private:
    int scoreS = 0;
    int scoreU = 0;
    std::vector<std::pair<char, int>> history; // save each move's points to undo later

    int countSUS() const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char symbol) const;
};

class SUSUI : public bgf::ConsoleUI<char> {
public:
    SUSUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

// AI player using minimax
class SUSAIPlayer : public bgf::Player<char> {
private:
    int minimax(SUSBoard& b, bool isMax, int alpha, int beta) const;

public:
    SUSAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

void run_sus_game();