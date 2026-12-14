#include "Diamond Tic-Tac-Toe.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>


DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLANK) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (!is_diamond_cell(r, c)) {
                board[r][c] = BLOCKED;
            }
        }
    }
}

bool DiamondBoard::is_diamond_cell(int r, int c) const {
    if (!in_bounds(r, c)) return false;
    return (std::abs(r - 2) + std::abs(c - 2)) <= 2;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_diamond_cell(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_diamond_cell(x, y) || board[x][y] == BLANK || board[x][y] == BLOCKED) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// Directions: 0 = horizontal, 1 = vertical, 2 = main diag (1, 1), 3 = anti diag (1, -1)
bool DiamondBoard::has_line_of_length(char sym, int len, int required_dir) const {
    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            int end_r = r + dr[required_dir] * (len - 1);
            int end_c = c + dc[required_dir] * (len - 1);

            if (!is_diamond_cell(r, c) || !is_diamond_cell(end_r, end_c)) {
                continue;
            }

            bool ok = true;
            for (int step = 0; step < len; ++step) {
                int nr = r + dr[required_dir] * step;
                int nc = c + dc[required_dir] * step;
                if (board[nr][nc] != sym) {
                    ok = false;
                    break;
                }
            }

            if (ok) return true;
        }
    }
    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    for (int d3 = 0; d3 < 4; ++d3) {
        if (!has_line_of_length(sym, 3, d3)) continue;

        for (int d4 = 0; d4 < 4; ++d4) {
            if (d3 == d4) continue;
            if (has_line_of_length(sym, 4, d4)) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 13 && !is_win(player);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(13 - n_moves);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_diamond_cell(r, c) && board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}


DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondAIPlayer::evaluate(const DiamondBoard& b) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (b.is_win(self_probe)) return 1000;
    if (b.is_win(opp_probe)) return -1000;

    int score = 0;
    char opp = opponent_symbol();
    for (int dir = 0; dir < 4; ++dir) {
        if (b.has_line_of_length(this->symbol, 3, dir)) score += 30;
        if (b.has_line_of_length(this->symbol, 4, dir)) score += 80;
        if (b.has_line_of_length(opp, 3, dir)) score -= 30;
        if (b.has_line_of_length(opp, 4, dir)) score -= 80;
    }
    return score;
}

int DiamondAIPlayer::minimax(DiamondBoard& sim_board, int depth, int max_depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 1000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 1000;
    if (sim_board.is_draw(self_probe) || depth >= max_depth) {
        return evaluate(sim_board);
    }

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& m : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(m);
            best = std::max(best, minimax(sim_board, depth + 1, max_depth, alpha, beta, false));
            sim_board.undo_move(m);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (const auto& m : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(m);
            best = std::min(best, minimax(sim_board, depth + 1, max_depth, alpha, beta, true));
            sim_board.undo_move(m);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
    const bgf::Board<char>* base_board = this->get_board_ptr();
    if (!base_board) return std::nullopt;

    DiamondBoard sim_board;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            char cell = base_board->get_cell(r, c);
            if (cell == 'X' || cell == 'O') {
                sim_board.update_board(bgf::Move<char>(r, c, cell));
            }
        }
    }

    auto moves = sim_board.get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;
    const int max_depth = (moves.size() > 8) ? 4 : 5;

    for (const auto& m : moves) {
        sim_board.update_board(m);
        int score = minimax(sim_board, 0, max_depth, best_score, std::numeric_limits<int>::max(), false);
        sim_board.undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}



DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 4 inside diamond): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}



void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}