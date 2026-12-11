#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class PyramidBoard : public bgf::Board<char> {
private:
    bool is_valid_cell(int x, int y) const;

public:
    PyramidBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class PyramidUI : public bgf::ConsoleUI<char> {
private:
    shared_ptr<bgf::Player<char>> create_player(string label, char symbol);

public:
    PyramidUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class PyramidAIPlayer : public bgf::Player<char> {
private:
    int minimax(PyramidBoard& b, int depth, int alpha, int beta, bool isMax) const;

public:
    PyramidAIPlayer(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};


void play_pyramid_xo();