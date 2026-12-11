#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class FourByFourBoard : public bgf::Board<char> {
public:
    FourByFourBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourByFourUI : public bgf::ConsoleUI<char> {
private:
    shared_ptr<bgf::Player<char>> create_player(string label, char symbol);

public:
    FourByFourUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class FourByFourAIPlayer : public bgf::Player<char> {
private:
    int maxDepth;
    int evaluate(const FourByFourBoard& b) const;
    int minimax(FourByFourBoard& b, int depth, int alpha, int beta, bool isMax) const;

public:
    FourByFourAIPlayer(string name, char symbol, int depth = 5);
    optional<bgf::Move<char>> choose_move() override;
};


void play_four_by_four();