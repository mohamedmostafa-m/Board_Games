#include "Word Tic-Tac-Toe.h"
#include <iostream>
#include <fstream>
#include <cctype>
#include <cstdlib>
#include <utility>

WordBoard::WordBoard(const std::string& dict_file) : bgf::Board<char>(3, 3, ' ') {
    load_dict(dict_file);
}

void WordBoard::load_dict(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        file.open("../" + filename);
    }
    if (!file.is_open()) {
        std::cout << "Warning: could not open " << filename << "\n";
        return;
    }

    std::string w;
    while (file >> w) {
        for (int i = 0; i < (int)w.size(); i++) {
            w[i] = toupper(w[i]);
        }
        if (w.size() == 3) {
            dict.insert(w);
        }
    }
}

bool WordBoard::check_word(char a, char b, char c) const {
    if (a == ' ' || b == ' ' || c == ' ') return false;
    std::string w = "";
    w += a;
    w += b;
    w += c;
    return dict.count(w) > 0;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char ch = toupper(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != ' ' || !isalpha(ch)) {
        return false;
    }

    board[x][y] = ch;
    n_moves++;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ' || n_moves <= 0) {
        return false;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}

bool WordBoard::has_valid_word() const {
    for (int i = 0; i < 3; i++) {
        if (check_word(board[i][0], board[i][1], board[i][2])) return true;
        if (check_word(board[0][i], board[1][i], board[2][i])) return true;
    }
    if (check_word(board[0][0], board[1][1], board[2][2])) return true;
    if (check_word(board[0][2], board[1][1], board[2][0])) return true;

    return false;
}

bool WordBoard::is_win(const bgf::Player<char>&) const {
    return has_valid_word();
}

bool WordBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !has_valid_word();
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                for (char ch = 'A'; ch <= 'Z'; ch++) {
                    moves.push_back(bgf::Move<char>(i, j, ch));
                }
            }
        }
    }
    return moves;
}

WordUI::WordUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char tags[2] = { '1', '2' };

    for (int i = 0; i < 2; i++) {
        std::string label = "Player " + std::to_string(i + 1);
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(name);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, tags[i]);
        }
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<WordAIPlayer>(name, tags[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, tags[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> WordUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    char letter;
    std::cout << player.get_name() << ", enter row (0-2), column (0-2), and letter (A-Z): ";
    if (!(std::cin >> r >> c >> letter)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, letter);
}

void run_word_game() {
    std::cout << "\n--- Word Tic-Tac-Toe ---\n";
    auto board = std::make_shared<WordBoard>("dic.txt");
    auto ui = std::make_shared<WordUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

// --- Smart AI (Bonus) ---

WordAIPlayer::WordAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

bool WordAIPlayer::opponent_can_win(WordBoard& sim) const {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sim.get_cell(i, j) == ' ') {
                for (char ch = 'A'; ch <= 'Z'; ch++) {
                    bgf::Move<char> m(i, j, ch);
                    sim.update_board(m);
                    bool win = sim.has_valid_word();
                    sim.undo_move(m);
                    if (win) return true;
                }
            }
        }
    }
    return false;
}

int WordAIPlayer::count_line_matches(const WordBoard& sim, char a, char b, char c) const {
    int filled = (a != ' ') + (b != ' ') + (c != ' ');
    if (filled < 2) return 0;

    int matches = 0;
    const auto& d = sim.get_dict();
    for (const auto& w : d) {
        if ((a == ' ' || w[0] == a) &&
            (b == ' ' || w[1] == b) &&
            (c == ' ' || w[2] == c)) {
            matches++;
        }
    }
    return matches;
}

int WordAIPlayer::score_move(const WordBoard& sim, int r, int c) const {
    int total = 0;
    total += count_line_matches(sim, sim.get_cell(r, 0), sim.get_cell(r, 1), sim.get_cell(r, 2));
    total += count_line_matches(sim, sim.get_cell(0, c), sim.get_cell(1, c), sim.get_cell(2, c));
    if (r == c) {
        total += count_line_matches(sim, sim.get_cell(0, 0), sim.get_cell(1, 1), sim.get_cell(2, 2));
    }
    if (r + c == 2) {
        total += count_line_matches(sim, sim.get_cell(0, 2), sim.get_cell(1, 1), sim.get_cell(2, 0));
    }
    return total;
}

std::optional<bgf::Move<char>> WordAIPlayer::choose_move() {
    const WordBoard* real_board = dynamic_cast<const WordBoard*>(this->get_board_ptr());
    if (!real_board) return std::nullopt;

    WordBoard sim = *real_board;
    std::vector<std::pair<int, int>> empty_cells;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sim.get_cell(i, j) == ' ') {
                empty_cells.push_back({ i, j });
            }
        }
    }
    if (empty_cells.empty()) return std::nullopt;

    // 1. win immediately if possible
    for (int k = 0; k < (int)empty_cells.size(); k++) {
        int r = empty_cells[k].first;
        int c = empty_cells[k].second;
        for (char ch = 'A'; ch <= 'Z'; ch++) {
            bgf::Move<char> m(r, c, ch);
            sim.update_board(m);
            bool wins = sim.has_valid_word();
            sim.undo_move(m);
            if (wins) return m;
        }
    }

    // 2. block a cell if the opponent can complete a word there next turn
    for (int k = 0; k < (int)empty_cells.size(); k++) {
        int r = empty_cells[k].first;
        int c = empty_cells[k].second;
        bool danger = false;

        for (char ch = 'A'; ch <= 'Z'; ch++) {
            bgf::Move<char> m(r, c, ch);
            sim.update_board(m);
            if (sim.has_valid_word()) danger = true;
            sim.undo_move(m);
            if (danger) break;
        }

        if (danger) {
            for (char ch = 'A'; ch <= 'Z'; ch++) {
                bgf::Move<char> block(r, c, ch);
                sim.update_board(block);
                bool safe = !opponent_can_win(sim);
                sim.undo_move(block);
                if (safe) return block;
            }
        }
    }

    // 3. otherwise pick a safe letter that sets up valid dictionary words
    int best_score = -1;
    std::vector<bgf::Move<char>> best_moves;

    for (int k = 0; k < (int)empty_cells.size(); k++) {
        int r = empty_cells[k].first;
        int c = empty_cells[k].second;
        for (char ch = 'A'; ch <= 'Z'; ch++) {
            bgf::Move<char> m(r, c, ch);
            sim.update_board(m);

            if (!opponent_can_win(sim)) {
                int sc = score_move(sim, r, c);
                if (sc > best_score) {
                    best_score = sc;
                    best_moves.clear();
                    best_moves.push_back(m);
                }
                else if (sc == best_score) {
                    best_moves.push_back(m);
                }
            }

            sim.undo_move(m);
        }
    }

    if (!best_moves.empty()) {
        return best_moves[rand() % best_moves.size()];
    }

    return bgf::Move<char>(empty_cells[0].first, empty_cells[0].second, 'Z');
}