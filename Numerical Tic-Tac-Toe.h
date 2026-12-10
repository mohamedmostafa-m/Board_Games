#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class NumericalBoard : public bgf::Board<int> {
private:
    bool used[10]{};
    bool check_line(int a, int b, int c) const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    unique_ptr<bgf::Board<int>> clone() const override;
    vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class NumericalUI : public bgf::ConsoleUI<int> {
private:
    shared_ptr<bgf::Player<int>> create_player(string label, int symbol);

public:
    NumericalUI();

    array<shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};

void play_numerical_xo();