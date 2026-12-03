#include "Memory Tic-Tac-Toe.h"
#include <iostream>

using namespace std;
using namespace bgf;

MemoryBoard::MemoryBoard() : Board<char>(3, 3, ' ') {}

bool MemoryBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool MemoryBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s)
            return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s)
            return true;
    }

    if (board[0][0] == s && board[1][1] == s && board[2][2] == s)
        return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        return true;

    return false;
}