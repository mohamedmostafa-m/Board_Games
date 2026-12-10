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


vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    vector<bgf::Move<int>> moves;
    int parity = symbol % 2;

    for (int num = 1; num <= 9; ++num) {
        if (!used[num] && (num % 2 == parity)) {
            for (int i = 0; i < rows; ++i) {
                for (int j = 0; j < columns; ++j) {
                    if (board[i][j] == 0) {
                        moves.emplace_back(i, j, num);
                    }
                }
            }
        }
    }

    return moves;
}

NumericalUI::NumericalUI()
    : bgf::ConsoleUI<int>(3) {
}

shared_ptr<bgf::Player<int>> NumericalUI::create_player(string label, int symbol) {
    string name = prompt_player_name(label);
    bgf::PlayerType type = prompt_player_type(label);

    if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
        return make_shared<bgf::RandomPlayer<int>>(name, symbol);
    }
    return make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
}

array<shared_ptr<bgf::Player<int>>, 2> NumericalUI::setup_players() {
    return {
        create_player("Player 1 (Odd: 1,3,5,7,9)", 1),
        create_player("Player 2 (Even: 2,4,6,8)", 2)
    };
}

optional<bgf::Move<int>> NumericalUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, num;
    bool is_odd = (player.get_symbol() % 2 == 1);

    cout << "\n" << player.get_name()
         << (is_odd ? " (Odd: 1,3,5,7,9)" : " (Even: 2,4,6,8)")
         << ", enter x, y (0-2) and number: ";

    while (!(cin >> x >> y >> num)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter x, y (0-2) and number: ";
    }

    return bgf::Move<int>(x, y, num);
}

void play_numerical_xo() {
    auto ui = make_shared<NumericalUI>();
    auto board = make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}