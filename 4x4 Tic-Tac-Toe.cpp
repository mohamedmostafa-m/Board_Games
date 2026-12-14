#include "4x4 Tic-Tac-Toe.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

using namespace std;

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, ' ') {
    board[0][0] = 'X';
    board[0][1] = 'O';
    board[0][2] = 'X';
    board[0][3] = 'O';

    board[3][0] = 'O';
    board[3][1] = 'X';
    board[3][2] = 'O';
    board[3][3] = 'X';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }

    int fx = move.get_from_x().value();
    int fy = move.get_from_y().value();
    int tx = move.get_x();
    int ty = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) {
        return false;
    }

    if (board[fx][fy] != s || board[tx][ty] != ' ') {
        return false;
    }

    if (abs(tx - fx) + abs(ty - fy) != 1) {
        return false;
    }

    board[fx][fy] = ' ';
    board[tx][ty] = s;
    ++n_moves;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }

    int fx = move.get_from_x().value();
    int fy = move.get_from_y().value();
    int tx = move.get_x();
    int ty = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) {
        return false;
    }

    if (board[tx][ty] != s || board[fx][fy] != ' ') {
        return false;
    }

    board[tx][ty] = ' ';
    board[fx][fy] = s;
    --n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) {
                return true;
            }
            if (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s) {
                return true;
            }
        }
    }

    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s) {
                return true;
            }
        }
        for (int j = 2; j < 4; ++j) {
            if (board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 2] == s) {
                return true;
            }
        }
    }

    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    return (n_moves >= 100 || get_valid_moves(opp).empty()) && !is_win(player);
}

unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return make_unique<FourByFourBoard>(*this);
}

vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    int dx[4] = { -1, 1, 0, 0 };
    int dy[4] = { 0, 0, -1, 1 };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == symbol) {
                for (int d = 0; d < 4; ++d) {
                    int nx = i + dx[d];
                    int ny = j + dy[d];
                    if (in_bounds(nx, ny) && board[nx][ny] == ' ') {
                        moves.emplace_back(nx, ny, symbol, i, j);
                    }
                }
            }
        }
    }

    return moves;
}

FourByFourUI::FourByFourUI()
    : bgf::ConsoleUI<char>(3) {
}

shared_ptr<bgf::Player<char>> FourByFourUI::create_player(string label, char symbol) {
    string name = prompt_player_name(label);
    bgf::PlayerType type = prompt_player_type(label);

    if (type == bgf::PlayerType::RANDOM) {
        return make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }
    if (type == bgf::PlayerType::AI) {
        return make_shared<FourByFourAIPlayer>(name, symbol, 5);
    }
    return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

array<shared_ptr<bgf::Player<char>>, 2> FourByFourUI::setup_players() {
    return {
        create_player("Player 1 (X)", 'X'),
        create_player("Player 2 (O)", 'O')
    };
}

optional<bgf::Move<char>> FourByFourUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, tx, ty;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter from_x, from_y, to_x, to_y (0-3): ";

    while (!(cin >> fx >> fy >> tx >> ty)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter from_x, from_y, to_x, to_y (0-3): ";
    }

    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}

FourByFourAIPlayer::FourByFourAIPlayer(string name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), maxDepth(depth) {
}

int FourByFourAIPlayer::evaluate(const FourByFourBoard& b) const {
    char me = this->symbol;
    char opp = (me == 'X') ? 'O' : 'X';
    int score = 0;

    for (int i = 1; i <= 2; ++i) {
        for (int j = 1; j <= 2; ++j) {
            if (b.get_cell(i, j) == me) score += 4;
            else if (b.get_cell(i, j) == opp) score -= 4;
        }
    }

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (b.get_cell(i, j) == me && b.get_cell(i, j + 1) == me) score += 10;
            if (b.get_cell(i, j) == opp && b.get_cell(i, j + 1) == opp) score -= 12;
            if (b.get_cell(j, i) == me && b.get_cell(j + 1, i) == me) score += 10;
            if (b.get_cell(j, i) == opp && b.get_cell(j + 1, i) == opp) score -= 12;
        }
    }

    return score;
}

int FourByFourAIPlayer::minimax(FourByFourBoard& b, int depth, int alpha, int beta, bool isMax) const {
    char me = this->symbol;
    char opp = (me == 'X') ? 'O' : 'X';

    bgf::Player<char> mePlayer("me", me, bgf::PlayerType::AI);
    bgf::Player<char> oppPlayer("opp", opp, bgf::PlayerType::AI);

    if (b.is_win(mePlayer)) return 1000 + depth;
    if (b.is_win(oppPlayer)) return -1000 - depth;
    if (depth == 0) return evaluate(b);

    char currentSym = isMax ? me : opp;
    vector<bgf::Move<char>> moves = b.get_valid_moves(currentSym);
    if (moves.empty()) return 0;

    sort(moves.begin(), moves.end(), [](const bgf::Move<char>& a, const bgf::Move<char>& c) {
        int distA = abs(a.get_x() - 1) + abs(a.get_y() - 1);
        int distC = abs(c.get_x() - 1) + abs(c.get_y() - 1);
        return distA < distC;
    });

    if (isMax) {
        int best = -100000;
        for (auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, depth - 1, alpha, beta, false);
            b.undo_move(m);
            best = max(best, val);
            alpha = max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = 100000;
        for (auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, depth - 1, alpha, beta, true);
            b.undo_move(m);
            best = min(best, val);
            beta = min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

optional<bgf::Move<char>> FourByFourAIPlayer::choose_move() {
    const FourByFourBoard* realBoard = dynamic_cast<const FourByFourBoard*>(this->get_board_ptr());
    if (!realBoard) return nullopt;

    vector<bgf::Move<char>> moves = realBoard->get_valid_moves(this->symbol);
    if (moves.empty()) return nullopt;

    sort(moves.begin(), moves.end(), [](const bgf::Move<char>& a, const bgf::Move<char>& c) {
        int distA = abs(a.get_x() - 1) + abs(a.get_y() - 1);
        int distC = abs(c.get_x() - 1) + abs(c.get_y() - 1);
        return distA < distC;
    });

    auto cloned = realBoard->clone();
    FourByFourBoard& temp = static_cast<FourByFourBoard&>(*cloned);

    int bestScore = -100000;
    bgf::Move<char> bestMove = moves[0];

    for (auto& m : moves) {
        temp.update_board(m);
        int score = minimax(temp, maxDepth - 1, bestScore, 100000, false);
        temp.undo_move(m);
        if (score > bestScore) {
            bestScore = score;
            bestMove = m;
        }
    }
    return bestMove;
}

void play_four_by_four() {
    auto ui = make_shared<FourByFourUI>();
    auto board = make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}