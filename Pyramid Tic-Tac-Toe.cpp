#include "Pyramid Tic-Tac-Toe.h"
#include <iostream>
#include <limits>

using namespace std;

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, '#') {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (is_valid_cell(i, j)) {
                board[i][j] = ' ';
            }
        }
    }
}

bool PyramidBoard::is_valid_cell(int x, int y) const {
    return x >= 0 && x < 3 && y >= (2 - x) && y <= (2 + x);
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_valid_cell(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_valid_cell(x, y) || board[x][y] == ' ') {
        return false;
    }

    board[x][y] = ' ';
    --n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    if (board[0][2] == s && board[1][2] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    if (board[0][2] == s && board[1][3] == s && board[2][4] == s) return true;
    if (board[1][1] == s && board[1][2] == s && board[1][3] == s) return true;

    for (int j = 0; j < 3; ++j) {
        if (board[2][j] == s && board[2][j + 1] == s && board[2][j + 2] == s) {
            return true;
        }
    }

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return make_unique<PyramidBoard>(*this);
}

vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (is_valid_cell(i, j) && board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

PyramidUI::PyramidUI()
    : bgf::ConsoleUI<char>(3) {
}

shared_ptr<bgf::Player<char>> PyramidUI::create_player(string label, char symbol) {
    string name = prompt_player_name(label);
    bgf::PlayerType type = prompt_player_type(label);

    if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
        return make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }
    return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

array<shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
    return {
        create_player("Player 1 (X)", 'X'),
        create_player("Player 2 (O)", 'O')
    };
}

optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter x (0-2) and y (0-4): ";

    while (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter x (0-2) and y (0-4): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

void play_pyramid_xo() {
    auto ui = make_shared<PyramidUI>();
    auto board = make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}