#include "Numerical Tic-Tac-Toe.h"
#include <iostream>
#include <limits>
using namespace std;

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, 0) {
}

bool NumericalBoard::check_line(int a, int b, int c) const {
    return a != 0 && b != 0 && c != 0 && (a + b + c == 15);
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != 0) {
        return false;
    }

    if (num < 1 || num > 9 || used[num]) {
        return false;
    }

    if ((n_moves % 2 == 0 && num % 2 == 0) || (n_moves % 2 == 1 && num % 2 == 1)) {
        return false;
    }

    board[x][y] = num;
    used[num] = true;
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == 0) {
        return false;
    }

    int num = board[x][y];
    used[num] = false;
    board[x][y] = 0;
    --n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    for (int i = 0; i < 3; ++i) {
        if (check_line(board[i][0], board[i][1], board[i][2]) ||
            check_line(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return check_line(board[0][0], board[1][1], board[2][2]) ||
           check_line(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return make_unique<NumericalBoard>(*this);
}