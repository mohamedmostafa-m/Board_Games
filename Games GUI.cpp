#include <windows.h>
#include <string>
#include <vector>
#include <memory>
#include <array>
#include <algorithm>
#include <cctype>
#include <cstring>

#include "BoardGame_Framework.h"
#include "SUS.h"
#include "Four-in-a-row.h"
#include "5x5 Tic-Tac-Toe.h"
#include "Word Tic-Tac-Toe.h"
#include "Misere Tic-Tac-Toe.h"
#include "Diamond Tic-Tac-Toe.h"
#include "4x4 Tic-Tac-Toe.h"
#include "Pyramid Tic-Tac-Toe.h"
#include "Numerical Tic-Tac-Toe.h"
#include "Infinity Tic-Tac-Toe.h"
#include "Memory Tic-Tac-Toe.h"

using namespace std;
using namespace bgf;

const int BASE_W = 980;
const int BASE_H = 660;
int winW = BASE_W;
int winH = BASE_H;

bool isFullscreen = false;
WINDOWPLACEMENT wpPrev = { sizeof(wpPrev) };

inline int sx(int x) { return (x * winW) / BASE_W; }
inline int sy(int y) { return (y * winH) / BASE_H; }
inline int smin(int v) { return min(sx(v), sy(v)); }
inline int sf(int fontSize) {
    double scale = min((double)winW / BASE_W, (double)winH / BASE_H);
    return max(11, (int)(fontSize * scale));
}
inline RECT srect(int l, int t, int r, int b) {
    return { sx(l), sy(t), sx(r), sy(b) };
}

const COLORREF COL_BG        = RGB(24, 30, 42);
const COLORREF COL_PANEL     = RGB(35, 43, 60);
const COLORREF COL_CARD      = RGB(44, 54, 75);
const COLORREF COL_EMPTY     = RGB(58, 68, 88);
const COLORREF COL_RED       = RGB(220, 62, 62);
const COLORREF COL_YELLOW    = RGB(236, 184, 52);
const COLORREF COL_BLUE_GLOW = RGB(56, 165, 225);
const COLORREF COL_GREEN     = RGB(52, 185, 120);
const COLORREF COL_TEXT      = RGB(240, 244, 250);
const COLORREF COL_MUTED     = RGB(155, 168, 190);

enum ScreenMode { SCREEN_MENU, SCREEN_GAME };

const vector<string> GAME_NAMES = {
    "1. SUS (3x3)",
    "2. Four-in-a-row (6x7)",
    "3. 5x5 Tic-Tac-Toe",
    "4. Word Tic-Tac-Toe",
    "5. Misere Tic-Tac-Toe",
    "6. Diamond Tic-Tac-Toe",
    "7. 4x4 Tic-Tac-Toe",
    "8. Pyramid Tic-Tac-Toe",
    "9. Numerical Tic-Tac-Toe",
    "10. Infinity Tic-Tac-Toe",
    "11. Memory Tic-Tac-Toe"
};

ScreenMode currentScreen = SCREEN_MENU;
int selectedGame = 1;
PlayerType p1Type = PlayerType::HUMAN;
PlayerType p2Type = PlayerType::AI;

shared_ptr<Board<char>> charBoard = nullptr;
shared_ptr<GameEngine<char>> charEngine = nullptr;

shared_ptr<Board<int>> intBoard = nullptr;
shared_ptr<GameEngine<int>> intEngine = nullptr;

int winsP1 = 0, winsP2 = 0;
char selectedCharInput = 'S';
int selectedNumInput = 1;
int selFromR = -1, selFromC = -1;

string statusText = "";
vector<string> moveLog;

HWND hEditP1 = NULL, hEditP2 = NULL;
HFONT hEditFont = NULL;
HBRUSH hEditBrush = NULL;
string p1CustomName = "Player 1";
string p2CustomName = "Player 2";

RECT gameCardRects[11];
RECT p1OptRects[3];
RECT p2OptRects[3];

RECT getStartMatchRect() { return srect(390, 565, 590, 610); }
RECT getRestartRect()    { return srect(635 + 18, 555, 635 + 148, 598); }
RECT getMenuRect()       { return srect(635 + 165, 555, 635 + 297, 598); }

void updateEditBoxes() {
    if (!hEditP1 || !hEditP2) return;
    if (currentScreen != SCREEN_MENU) {
        ShowWindow(hEditP1, SW_HIDE);
        ShowWindow(hEditP2, SW_HIDE);
        return;
    }

    int cols = 3, cardW = 290, gapX = 22;
    int setupLeft = (BASE_W - (cols * cardW + (cols - 1) * gapX)) / 2;
    int setupRight = setupLeft + 3 * cardW + 2 * gapX;
    int p1Left = setupLeft + 20;
    int p2Left = setupRight - 435;

    RECT r1 = srect(p1Left + 130, 448 + 11, setupLeft + 420, 448 + 38);
    RECT r2 = srect(p2Left + 130, 448 + 11, setupRight - 32, 448 + 38);

    MoveWindow(hEditP1, r1.left, r1.top, r1.right - r1.left, r1.bottom - r1.top, TRUE);
    MoveWindow(hEditP2, r2.left, r2.top, r2.right - r2.left, r2.bottom - r2.top, TRUE);

    if (hEditFont) DeleteObject(hEditFont);
    hEditFont = CreateFontA(sf(16), 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                            DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SendMessage(hEditP1, WM_SETFONT, (WPARAM)hEditFont, TRUE);
    SendMessage(hEditP2, WM_SETFONT, (WPARAM)hEditFont, TRUE);

    ShowWindow(hEditP1, SW_SHOW);
    ShowWindow(hEditP2, SW_SHOW);
}

void toggleFullscreen(HWND hwnd) {
    DWORD dwStyle = GetWindowLong(hwnd, GWL_STYLE);
    if (!isFullscreen) {
        MONITORINFO mi = { sizeof(mi) };
        if (GetWindowPlacement(hwnd, &wpPrev) &&
            GetMonitorInfo(MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY), &mi)) {
            SetWindowLong(hwnd, GWL_STYLE, (dwStyle & ~WS_OVERLAPPEDWINDOW) | WS_CLIPCHILDREN);
            SetWindowPos(hwnd, HWND_TOP,
                         mi.rcMonitor.left, mi.rcMonitor.top,
                         mi.rcMonitor.right - mi.rcMonitor.left,
                         mi.rcMonitor.bottom - mi.rcMonitor.top,
                         SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
            isFullscreen = true;
        }
    } else {
        SetWindowLong(hwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN);
        SetWindowPlacement(hwnd, &wpPrev);
        SetWindowPos(hwnd, NULL, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                     SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        isFullscreen = false;
    }
    updateEditBoxes();
}

string playerTypeLabel(PlayerType t) {
    if (t == PlayerType::HUMAN) return "Human";
    if (t == PlayerType::RANDOM) return "Random Bot";
    return "Smart AI";
}

string playerShortTag(PlayerType t, int playerNum) {
    if (t == PlayerType::HUMAN) return (playerNum == 1) ? "P1" : "P2";
    if (t == PlayerType::RANDOM) return "BOT";
    return "AI";
}

PlayerType indexToPlayerType(int idx) {
    if (idx == 0) return PlayerType::HUMAN;
    if (idx == 1) return PlayerType::RANDOM;
    return PlayerType::AI;
}

int playerTypeToIndex(PlayerType t) {
    if (t == PlayerType::HUMAN) return 0;
    if (t == PlayerType::RANDOM) return 1;
    return 2;
}

void drawRoundBox(HDC hdc, RECT r, int radius, COLORREF fill, COLORREF border, int borderW = 1) {
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, borderW, border);
    HGDIOBJ oldB = SelectObject(hdc, brush);
    HGDIOBJ oldP = SelectObject(hdc, pen);

    RoundRect(hdc, r.left, r.top, r.right, r.bottom, radius, radius);

    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(brush);
    DeleteObject(pen);
}

void drawTextCenter(HDC hdc, const string& text, RECT r, COLORREF color, int fontSize, bool bold = true) {
    HFONT font = CreateFontA(fontSize, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL,
                             FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                             OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HGDIOBJ oldF = SelectObject(hdc, font);
    SetTextColor(hdc, color);
    SetBkMode(hdc, TRANSPARENT);

    DrawTextA(hdc, text.c_str(), -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    SelectObject(hdc, oldF);
    DeleteObject(font);
}

void addLog(const string& entry) {
    moveLog.push_back(entry);
    if (moveLog.size() > 5) {
        moveLog.erase(moveLog.begin());
    }
}

bool isNumericalGame() {
    return selectedGame == 8;
}

bool isGameInProgress() {
    if (isNumericalGame()) return intEngine && intEngine->get_status() == GameStatus::IN_PROGRESS;
    return charEngine && charEngine->get_status() == GameStatus::IN_PROGRESS;
}

bool isCurrentTurnAI() {
    if (!isGameInProgress()) return false;
    if (isNumericalGame()) return intEngine->get_current_player().get_type() != PlayerType::HUMAN;
    return charEngine->get_current_player().get_type() != PlayerType::HUMAN;
}

shared_ptr<Player<char>> makeCharPlayer(int gameIdx, string name, char sym, PlayerType type) {
    if (type == PlayerType::HUMAN) {
        return make_shared<Player<char>>(name, sym, PlayerType::HUMAN);
    }
    if (type == PlayerType::RANDOM) {
        return make_shared<RandomPlayer<char>>(name, sym);
    }

    switch (gameIdx) {
        case 0: return make_shared<SUSAIPlayer>(name, sym);
        case 1: return make_shared<FourInARowAIPlayer>(name, sym, 6);
        case 2: return make_shared<FiveByFiveAIPlayer>(name, sym, 3);
        case 3: return make_shared<WordAIPlayer>(name, sym);
        case 4: return make_shared<MisereAIPlayer>(name, sym);
        case 5: return make_shared<DiamondAIPlayer>(name, sym);
        case 6: return make_shared<FourByFourAIPlayer>(name, sym, 5);
        case 7: return make_shared<PyramidAIPlayer>(name, sym);
        default: return make_shared<RandomPlayer<char>>(name, sym);
    }
}

void startSelectedGame(HWND hwnd, bool resetWins = false) {
    KillTimer(hwnd, 1);
    if (resetWins) {
        winsP1 = 0;
        winsP2 = 0;
    }

    char buf1[64] = {0}, buf2[64] = {0};
    if (hEditP1) GetWindowTextA(hEditP1, buf1, 63);
    if (hEditP2) GetWindowTextA(hEditP2, buf2, 63);
    p1CustomName = (strlen(buf1) > 0) ? string(buf1) : "Player 1";
    p2CustomName = (strlen(buf2) > 0) ? string(buf2) : "Player 2";

    if (hEditP1) ShowWindow(hEditP1, SW_HIDE);
    if (hEditP2) ShowWindow(hEditP2, SW_HIDE);

    charBoard = nullptr;
    charEngine = nullptr;
    intBoard = nullptr;
    intEngine = nullptr;
    selFromR = -1;
    selFromC = -1;
    moveLog.clear();

    string n1 = p1CustomName;
    string n2 = p2CustomName;

    if (isNumericalGame()) {
        auto b = make_shared<NumericalBoard>();
        array<shared_ptr<Player<int>>, 2> players;
        players[0] = (p1Type == PlayerType::HUMAN)
                     ? make_shared<Player<int>>(n1, 1, PlayerType::HUMAN)
                     : static_pointer_cast<Player<int>>(make_shared<RandomPlayer<int>>(n1, 1));
        players[1] = (p2Type == PlayerType::HUMAN)
                     ? make_shared<Player<int>>(n2, 2, PlayerType::HUMAN)
                     : static_pointer_cast<Player<int>>(make_shared<RandomPlayer<int>>(n2, 2));

        intBoard = b;
        intEngine = make_shared<GameEngine<int>>(b, players, nullptr);
        selectedNumInput = 1;
    } else {
        switch (selectedGame) {
            case 0: charBoard = make_shared<SUSBoard>(); break;
            case 1: charBoard = make_shared<FourInARowBoard>(); break;
            case 2: charBoard = make_shared<FiveByFiveBoard>(); break;
            case 3: charBoard = make_shared<WordBoard>("dic.txt"); break;
            case 4: charBoard = make_shared<MisereBoard>(); break;
            case 5: charBoard = make_shared<DiamondBoard>(); break;
            case 6: charBoard = make_shared<FourByFourBoard>(); break;
            case 7: charBoard = make_shared<PyramidBoard>(); break;
            case 9: charBoard = make_shared<InfinityBoard>(); break;
            case 10: charBoard = make_shared<MemoryBoard>(); break;
        }

        char s1 = (selectedGame == 0) ? 'S' : 'X';
        char s2 = (selectedGame == 0) ? 'U' : 'O';

        array<shared_ptr<Player<char>>, 2> players = {
            makeCharPlayer(selectedGame, n1, s1, p1Type),
            makeCharPlayer(selectedGame, n2, s2, p2Type)
        };

        charEngine = make_shared<GameEngine<char>>(charBoard, players, nullptr);
        selectedCharInput = (selectedGame == 0) ? 'S' : 'A';
    }

    currentScreen = SCREEN_GAME;
    addLog("Match started!");

    if (isCurrentTurnAI()) {
        PlayerType curT = isNumericalGame() ? intEngine->get_current_player().get_type()
                                            : charEngine->get_current_player().get_type();
        statusText = (curT == PlayerType::RANDOM) ? "Bot is playing..." : "AI is thinking...";
        SetTimer(hwnd, 1, 300, NULL);
    } else {
        statusText = (selectedGame == 6) ? "Select your piece to move" : "Your Turn";
    }
    InvalidateRect(hwnd, NULL, FALSE);
}

void checkEndState(HWND hwnd) {
    if (isNumericalGame()) {
        GameStatus st = intEngine->get_status();
        if (st != GameStatus::IN_PROGRESS) {
            statusText = intEngine->get_status_message();
            addLog(statusText);
            if (st == GameStatus::WIN) {
                if (intEngine->get_current_player().get_symbol() == 1) winsP1++;
                else winsP2++;
            }
            KillTimer(hwnd, 1);
        }
    } else {
        GameStatus st = charEngine->get_status();
        if (st != GameStatus::IN_PROGRESS) {
            statusText = charEngine->get_status_message();
            addLog(statusText);
            char curSym = charEngine->get_current_player().get_symbol();
            char p1Sym = (selectedGame == 0) ? 'S' : 'X';
            if (st == GameStatus::WIN) {
                if (curSym == p1Sym) winsP1++;
                else winsP2++;
            } else if (st == GameStatus::LOSE) {
                if (curSym == p1Sym) winsP2++;
                else winsP1++;
            }
            KillTimer(hwnd, 1);
        }
    }
}

void updateMenuRects() {
    int cols = 3, cardW = 290, cardH = 68, gapX = 22, gapY = 14;
    int startX = (BASE_W - (cols * cardW + (cols - 1) * gapX)) / 2;
    int startY = 74;

    for (int i = 0; i < 11; i++) {
        int r = i / cols;
        int c = i % cols;
        int x = startX + c * (cardW + gapX);
        int y = startY + r * (cardH + gapY);
        gameCardRects[i] = srect(x, y, x + cardW, y + cardH);
    }

    int setupLeft = startX;
    int setupRight = startX + 3 * cardW + 2 * gapX;

    int p1Left = setupLeft + 20;
    for (int k = 0; k < 3; k++) {
        int bx = p1Left + 14 + k * 131;
        p1OptRects[k] = srect(bx, 448 + 48, bx + 123, 550 - 12);
    }

    int p2Left = setupRight - 435;
    for (int k = 0; k < 3; k++) {
        int bx = p2Left + 14 + k * 131;
        p2OptRects[k] = srect(bx, 448 + 48, bx + 123, 550 - 12);
    }
}

void drawMainMenu(HDC hdc) {
    updateMenuRects();

    RECT headerBar = { 0, 0, winW, sy(56) };
    HBRUSH hBrush = CreateSolidBrush(RGB(30, 37, 52));
    FillRect(hdc, &headerBar, hBrush);
    DeleteObject(hBrush);
    drawTextCenter(hdc, "CS213 BOARD GAME SUITE - GAME LAUNCHER", headerBar, COL_TEXT, sf(21), true);

    for (int i = 0; i < 11; i++) {
        bool isSel = (i == selectedGame);
        COLORREF fill = isSel ? RGB(42, 56, 82) : COL_PANEL;
        COLORREF border = isSel ? COL_BLUE_GLOW : RGB(62, 74, 98);
        drawRoundBox(hdc, gameCardRects[i], smin(12), fill, border, isSel ? 3 : 1);
        drawTextCenter(hdc, GAME_NAMES[i], gameCardRects[i], isSel ? COL_TEXT : RGB(210, 220, 235), sf(18), true);
    }

    int cols = 3, cardW = 290, gapX = 22;
    int setupLeft = (BASE_W - (cols * cardW + (cols - 1) * gapX)) / 2;
    int setupRight = setupLeft + 3 * cardW + 2 * gapX;

    RECT setupPanel = srect(setupLeft, 405, setupRight, 642);
    drawRoundBox(hdc, setupPanel, smin(14), RGB(30, 37, 52), RGB(55, 66, 90), 1);

    drawTextCenter(hdc, "MATCH CONFIGURATION & PLAYER SETUP",
                   srect(setupLeft, 412, setupRight, 442), COL_MUTED, sf(15), true);

    const char* optLabels[3] = { "HUMAN", "RANDOM BOT", "SMART AI" };

    int p1Left = setupLeft + 20;
    RECT p1Box = srect(p1Left, 448, setupLeft + 435, 550);
    drawRoundBox(hdc, p1Box, smin(12), COL_PANEL, RGB(65, 78, 105), 1);

    int dotD = smin(22);
    HBRUSH rBrush = CreateSolidBrush(COL_RED);
    SelectObject(hdc, rBrush);
    Ellipse(hdc, sx(p1Left + 16), sy(448 + 14), sx(p1Left + 16) + dotD, sy(448 + 14) + dotD);
    DeleteObject(rBrush);
    drawTextCenter(hdc, "P1 Name:", srect(p1Left + 40, 448 + 10, p1Left + 125, 448 + 40), COL_TEXT, sf(15), true);

    int p1SelIdx = playerTypeToIndex(p1Type);
    for (int k = 0; k < 3; k++) {
        bool active = (p1SelIdx == k);
        drawRoundBox(hdc, p1OptRects[k], smin(8), active ? COL_RED : COL_CARD, active ? COL_TEXT : RGB(70, 82, 105), active ? 2 : 1);
        drawTextCenter(hdc, optLabels[k], p1OptRects[k], active ? RGB(255, 255, 255) : COL_MUTED, sf(14), true);
    }

    int p2Left = setupRight - 435;
    RECT p2Box = srect(p2Left, 448, setupRight - 20, 550);
    drawRoundBox(hdc, p2Box, smin(12), COL_PANEL, RGB(65, 78, 105), 1);

    HBRUSH yBrush = CreateSolidBrush(COL_YELLOW);
    SelectObject(hdc, yBrush);
    Ellipse(hdc, sx(p2Left + 16), sy(448 + 14), sx(p2Left + 16) + dotD, sy(448 + 14) + dotD);
    DeleteObject(yBrush);
    drawTextCenter(hdc, "P2 Name:", srect(p2Left + 40, 448 + 10, p2Left + 125, 448 + 40), COL_TEXT, sf(15), true);

    int p2SelIdx = playerTypeToIndex(p2Type);
    for (int k = 0; k < 3; k++) {
        bool active = (p2SelIdx == k);
        drawRoundBox(hdc, p2OptRects[k], smin(8), active ? COL_YELLOW : COL_CARD, active ? COL_TEXT : RGB(70, 82, 105), active ? 2 : 1);
        drawTextCenter(hdc, optLabels[k], p2OptRects[k], active ? RGB(25, 30, 40) : COL_MUTED, sf(14), true);
    }

    RECT btnStart = getStartMatchRect();
    drawRoundBox(hdc, btnStart, smin(10), COL_BLUE_GLOW, RGB(140, 210, 255), 2);
    drawTextCenter(hdc, "START MATCH", btnStart, RGB(18, 24, 34), sf(18), true);

    string cleanGame = GAME_NAMES[selectedGame].substr(GAME_NAMES[selectedGame].find(' ') + 1);
    string summary = "Selected: " + cleanGame + "   |   " + playerTypeLabel(p1Type) + "  vs  " + playerTypeLabel(p2Type);
    drawTextCenter(hdc, summary, srect(setupLeft, 612, setupRight, 638), COL_MUTED, sf(14), false);
}

void getGridMetrics(int rows, int cols, int& cellSize, int& gap, int& startX, int& startY, int& dockH) {
    bool hasDock = (selectedGame == 0 || selectedGame == 3 || selectedGame == 6 || selectedGame == 8);
    dockH = hasDock ? sy(85) : 0;

    int areaX = sx(25), areaY = sy(25);
    int areaW = sx(590), areaH = sy(600);

    int availW = areaW - sx(40);
    int availH = areaH - sy(40) - dockH;

    gap = smin((cols >= 6) ? 8 : 12);
    int cw = (availW - (cols - 1) * gap) / cols;
    int ch = (availH - (rows - 1) * gap) / rows;
    cellSize = min(cw, ch);

    int totalW = cols * cellSize + (cols - 1) * gap;
    int totalH = rows * cellSize + (rows - 1) * gap;
    startX = areaX + (areaW - totalW) / 2;
    startY = areaY + (areaH - dockH - totalH) / 2;
}

void drawGameBoard(HDC hdc) {
    RECT bg = srect(25, 25, 25 + 590, 25 + 600);
    drawRoundBox(hdc, bg, smin(16), COL_PANEL, RGB(48, 58, 80), 2);

    int rows = isNumericalGame() ? intBoard->get_rows() : charBoard->get_rows();
    int cols = isNumericalGame() ? intBoard->get_columns() : charBoard->get_columns();

    int cellSize, gap, startX, startY, dockH;
    getGridMetrics(rows, cols, cellSize, gap, startX, startY, dockH);
    int rad = smin(14);

    if (isNumericalGame()) {
        auto mat = intBoard->get_display_matrix();
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                RECT cell = { startX + c * (cellSize + gap), startY + r * (cellSize + gap),
                              startX + c * (cellSize + gap) + cellSize, startY + r * (cellSize + gap) + cellSize };
                int val = mat[r][c];
                if (val == 0) {
                    drawRoundBox(hdc, cell, rad, COL_EMPTY, RGB(70, 82, 105), 1);
                } else {
                    bool isOdd = (val % 2 == 1);
                    drawRoundBox(hdc, cell, rad, isOdd ? COL_RED : COL_YELLOW, COL_TEXT, 2);
                    drawTextCenter(hdc, to_string(val), cell, isOdd ? RGB(255, 255, 255) : RGB(30, 35, 45), cellSize / 2, true);
                }
            }
        }
    } else {
        auto mat = (selectedGame == 10 && !isGameInProgress())
                   ? charBoard->get_board_matrix()
                   : charBoard->get_display_matrix();

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (selectedGame == 7 && !(c >= (2 - r) && c <= (2 + r))) continue;
                if (selectedGame == 5 && (abs(r - 2) + abs(c - 2) > 2)) continue;

                RECT cell = { startX + c * (cellSize + gap), startY + r * (cellSize + gap),
                              startX + c * (cellSize + gap) + cellSize, startY + r * (cellSize + gap) + cellSize };

                if (selectedGame == 1 && r == 0) {
                    RECT guide = { cell.left + sx(8), cell.top - sy(12), cell.right - sx(8), cell.top - sy(5) };
                    drawRoundBox(hdc, guide, smin(4), RGB(85, 100, 128), RGB(85, 100, 128));
                }

                char val = mat[r][c];
                bool isSelected4x4 = (selectedGame == 6 && r == selFromR && c == selFromC);

                if (val == 'X' || val == 'S') {
                    drawRoundBox(hdc, cell, rad, COL_RED, isSelected4x4 ? COL_BLUE_GLOW : RGB(245, 100, 100), isSelected4x4 ? 4 : 2);
                    drawTextCenter(hdc, string(1, val), cell, RGB(255, 255, 255), cellSize / 2, true);
                } else if (val == 'O' || val == 'U') {
                    drawRoundBox(hdc, cell, rad, COL_YELLOW, isSelected4x4 ? COL_BLUE_GLOW : RGB(255, 215, 90), isSelected4x4 ? 4 : 2);
                    drawTextCenter(hdc, string(1, val), cell, RGB(30, 35, 45), cellSize / 2, true);
                } else if (val == '?') {
                    drawRoundBox(hdc, cell, rad, RGB(80, 95, 130), COL_BLUE_GLOW, 2);
                    drawTextCenter(hdc, "?", cell, COL_TEXT, cellSize / 2, true);
                } else if (val != ' ' && val != '#') {
                    drawRoundBox(hdc, cell, rad, COL_BLUE_GLOW, COL_TEXT, 2);
                    drawTextCenter(hdc, string(1, val), cell, RGB(255, 255, 255), cellSize / 2, true);
                } else {
                    drawRoundBox(hdc, cell, rad, COL_EMPTY, RGB(70, 82, 105), 1);
                }
            }
        }
    }

    int dockBaseY = 25 + 600 - 78;
    if (selectedGame == 0) {
        RECT bS = srect(25 + 185, dockBaseY, 25 + 285, dockBaseY + 55);
        RECT bU = srect(25 + 305, dockBaseY, 25 + 405, dockBaseY + 55);
        drawRoundBox(hdc, bS, smin(10), selectedCharInput == 'S' ? COL_RED : COL_CARD, COL_TEXT, selectedCharInput == 'S' ? 2 : 1);
        drawTextCenter(hdc, "Place S", bS, COL_TEXT, sf(18));
        drawRoundBox(hdc, bU, smin(10), selectedCharInput == 'U' ? COL_YELLOW : COL_CARD, COL_TEXT, selectedCharInput == 'U' ? 2 : 1);
        drawTextCenter(hdc, "Place U", bU, selectedCharInput == 'U' ? RGB(30, 35, 45) : COL_TEXT, sf(18));
    } else if (selectedGame == 3) {
        for (int i = 0; i < 26; i++) {
            int rowIdx = i / 13;
            int colIdx = i % 13;
            int bx = 25 + 22 + colIdx * 42;
            int by = dockBaseY - 5 + rowIdx * 36;
            RECT br = srect(bx, by, bx + 38, by + 32);
            char ch = 'A' + i;
            drawRoundBox(hdc, br, smin(6), (selectedCharInput == ch) ? COL_BLUE_GLOW : COL_CARD, RGB(75, 90, 115), 1);
            drawTextCenter(hdc, string(1, ch), br, COL_TEXT, sf(15));
        }
    } else if (selectedGame == 8) {
        for (int num = 1; num <= 9; num++) {
            int bx = 25 + 38 + (num - 1) * 58;
            RECT br = srect(bx, dockBaseY + 5, bx + 50, dockBaseY + 50);
            bool isOddTurn = isGameInProgress() && (intEngine->get_current_player().get_symbol() % 2 == 1);
            bool validParity = (num % 2 == (isOddTurn ? 1 : 0));
            COLORREF fill = !validParity ? RGB(30, 36, 48) : (selectedNumInput == num ? COL_GREEN : COL_CARD);
            drawRoundBox(hdc, br, smin(8), fill, validParity ? COL_TEXT : RGB(55, 65, 85), selectedNumInput == num ? 2 : 1);
            drawTextCenter(hdc, to_string(num), br, validParity ? COL_TEXT : COL_MUTED, sf(18));
        }
    } else if (selectedGame == 6) {
        RECT tipR = srect(25 + 20, dockBaseY + 5, 25 + 590 - 20, dockBaseY + 50);
        drawRoundBox(hdc, tipR, smin(10), COL_CARD, RGB(65, 78, 105), 1);
        string msg = (selFromR == -1) ? "Step 1: Click one of your pieces" : "Step 2: Click an adjacent empty cell";
        drawTextCenter(hdc, msg, tipR, COL_BLUE_GLOW, sf(16));
    }
}

void drawSidebar(HDC hdc) {
    RECT panel = srect(635, 25, 635 + 315, 25 + 600);
    drawRoundBox(hdc, panel, smin(16), COL_PANEL, RGB(48, 58, 80), 2);

    string cleanTitle = GAME_NAMES[selectedGame].substr(GAME_NAMES[selectedGame].find(' ') + 1);
    drawTextCenter(hdc, cleanTitle, srect(635 + 10, 35, 635 + 315 - 10, 70), COL_TEXT, sf(20), true);

    int avatarD = smin(50);
    RECT p1Cir = { sx(635 + 58), sy(82), sx(635 + 58) + avatarD, sy(82) + avatarD };
    HBRUSH bBlue = CreateSolidBrush(RGB(55, 130, 195));
    SelectObject(hdc, bBlue);
    Ellipse(hdc, p1Cir.left, p1Cir.top, p1Cir.right, p1Cir.bottom);
    DeleteObject(bBlue);
    drawTextCenter(hdc, playerShortTag(p1Type, 1), p1Cir, COL_TEXT, sf(16));

    drawTextCenter(hdc, "VS", srect(635 + 132, 92, 635 + 182, 122), COL_MUTED, sf(15));

    RECT p2Cir = { sx(635 + 205), sy(82), sx(635 + 205) + avatarD, sy(82) + avatarD };
    HBRUSH bYel = CreateSolidBrush(COL_YELLOW);
    SelectObject(hdc, bYel);
    Ellipse(hdc, p2Cir.left, p2Cir.top, p2Cir.right, p2Cir.bottom);
    DeleteObject(bYel);
    drawTextCenter(hdc, playerShortTag(p2Type, 2), p2Cir, RGB(30, 35, 45), sf(16));

    drawTextCenter(hdc, p1CustomName, srect(635 + 20, 136, 635 + 146, 158), COL_MUTED, sf(14), false);
    drawTextCenter(hdc, p2CustomName, srect(635 + 168, 136, 635 + 294, 158), COL_MUTED, sf(14), false);

    RECT turnBox = srect(635 + 18, 172, 635 + 315 - 18, 232);
    bool active = isGameInProgress();
    drawRoundBox(hdc, turnBox, smin(12), RGB(28, 36, 52), active ? COL_BLUE_GLOW : COL_YELLOW, 2);
    drawTextCenter(hdc, "Active Turn:", { turnBox.left, turnBox.top + sy(6), turnBox.right, turnBox.top + sy(26) }, COL_MUTED, sf(13), false);

    string turnName = "Match Finished";
    if (active) {
        turnName = isNumericalGame() ? intEngine->get_current_player().get_name()
                                     : charEngine->get_current_player().get_name();
    }
    drawTextCenter(hdc, turnName, { turnBox.left, turnBox.top + sy(26), turnBox.right, turnBox.bottom - sy(4) }, COL_TEXT, sf(19), true);

    RECT scoreBox = srect(635 + 18, 245, 635 + 315 - 18, 315);
    drawRoundBox(hdc, scoreBox, smin(12), RGB(28, 36, 52), RGB(55, 66, 90), 1);

    int leftScore = winsP1, rightScore = winsP2;
    string scoreHeader = "MATCH WINS (P1 - P2)";
    if (selectedGame == 0 && charBoard) {
        auto sb = dynamic_pointer_cast<SUSBoard>(charBoard);
        leftScore = sb->get_score('S');
        rightScore = sb->get_score('U');
        scoreHeader = "SUS SCORE (S - U)";
    } else if (selectedGame == 2 && charBoard) {
        auto fb = dynamic_pointer_cast<FiveByFiveBoard>(charBoard);
        leftScore = fb->count_three_in_a_row('X');
        rightScore = fb->count_three_in_a_row('O');
        scoreHeader = "3-IN-A-ROW (X - O)";
    }

    drawTextCenter(hdc, scoreHeader, { scoreBox.left, scoreBox.top + sy(5), scoreBox.right, scoreBox.top + sy(25) }, COL_MUTED, sf(12), false);
    string scoreStr = "[ " + to_string(leftScore) + " ]  -  [ " + to_string(rightScore) + " ]";
    drawTextCenter(hdc, scoreStr, { scoreBox.left, scoreBox.top + sy(25), scoreBox.right, scoreBox.bottom - sy(5) }, COL_TEXT, sf(25), true);

    drawTextCenter(hdc, statusText, srect(635 + 12, 325, 635 + 315 - 12, 355), COL_BLUE_GLOW, sf(14), false);

    RECT logBox = srect(635 + 18, 365, 635 + 315 - 18, 535);
    drawRoundBox(hdc, logBox, smin(10), RGB(24, 30, 42), RGB(50, 60, 82), 1);

    HFONT logFont = CreateFontA(sf(14), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                                DEFAULT_PITCH | FF_SWISS, "Consolas");
    SelectObject(hdc, logFont);
    SetTextColor(hdc, COL_MUTED);
    for (size_t i = 0; i < moveLog.size(); i++) {
        RECT lineR = { logBox.left + sx(12), logBox.top + sy(10 + (int)i * 29),
                       logBox.right - sx(10), logBox.top + sy(38 + (int)i * 29) };
        DrawTextA(hdc, moveLog[i].c_str(), -1, &lineR, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }
    DeleteObject(logFont);

    RECT btnR = getRestartRect();
    drawRoundBox(hdc, btnR, smin(10), RGB(48, 58, 80), RGB(80, 95, 125), 1);
    drawTextCenter(hdc, "Restart", btnR, COL_TEXT, sf(16), true);

    RECT btnM = getMenuRect();
    drawRoundBox(hdc, btnM, smin(10), RGB(48, 58, 80), RGB(80, 95, 125), 1);
    drawTextCenter(hdc, "Main Menu", btnM, COL_TEXT, sf(16), true);
}

void handleBoardClick(HWND hwnd, int mx, int my) {
    if (!isGameInProgress() || isCurrentTurnAI()) return;

    int dockBaseY = 25 + 600 - 78;
    POINT pt = { mx, my };

    if (selectedGame == 0) {
        RECT bS = srect(25 + 185, dockBaseY, 25 + 285, dockBaseY + 55);
        RECT bU = srect(25 + 305, dockBaseY, 25 + 405, dockBaseY + 55);
        if (PtInRect(&bS, pt)) { selectedCharInput = 'S'; InvalidateRect(hwnd, NULL, FALSE); return; }
        if (PtInRect(&bU, pt)) { selectedCharInput = 'U'; InvalidateRect(hwnd, NULL, FALSE); return; }
    } else if (selectedGame == 3) {
        for (int i = 0; i < 26; i++) {
            int bx = 25 + 22 + (i % 13) * 42;
            int by = dockBaseY - 5 + (i / 13) * 36;
            RECT br = srect(bx, by, bx + 38, by + 32);
            if (PtInRect(&br, pt)) {
                selectedCharInput = 'A' + i;
                InvalidateRect(hwnd, NULL, FALSE);
                return;
            }
        }
    } else if (selectedGame == 8) {
        for (int num = 1; num <= 9; num++) {
            int bx = 25 + 38 + (num - 1) * 58;
            RECT br = srect(bx, dockBaseY + 5, bx + 50, dockBaseY + 50);
            if (PtInRect(&br, pt)) {
                selectedNumInput = num;
                InvalidateRect(hwnd, NULL, FALSE);
                return;
            }
        }
    }

    int rows = isNumericalGame() ? intBoard->get_rows() : charBoard->get_rows();
    int cols = isNumericalGame() ? intBoard->get_columns() : charBoard->get_columns();
    int cellSize, gap, startX, startY, dockH;
    getGridMetrics(rows, cols, cellSize, gap, startX, startY, dockH);

    int clickedR = -1, clickedC = -1;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            RECT cell = { startX + c * (cellSize + gap), startY + r * (cellSize + gap),
                          startX + c * (cellSize + gap) + cellSize, startY + r * (cellSize + gap) + cellSize };
            if (PtInRect(&cell, pt)) {
                clickedR = r;
                clickedC = c;
                break;
            }
        }
    }
    if (clickedR == -1) return;

    bool moved = false;
    if (isNumericalGame()) {
        Move<int> m(clickedR, clickedC, selectedNumInput);
        if (intEngine->submit_move(m)) {
            addLog("Placed " + to_string(selectedNumInput) + " at (" + to_string(clickedR) + "," + to_string(clickedC) + ")");
            selectedNumInput = (selectedNumInput % 2 == 1) ? 2 : 1;
            moved = true;
        }
    } else if (selectedGame == 6) {
        char mySym = charEngine->get_current_player().get_symbol();
        if (charBoard->get_cell(clickedR, clickedC) == mySym) {
            selFromR = clickedR;
            selFromC = clickedC;
            InvalidateRect(hwnd, NULL, FALSE);
            return;
        } else if (selFromR != -1) {
            Move<char> m(clickedR, clickedC, mySym, selFromR, selFromC);
            if (charEngine->submit_move(m)) {
                addLog(string(1, mySym) + " moved (" + to_string(selFromR) + "," + to_string(selFromC) + ")->(" + to_string(clickedR) + "," + to_string(clickedC) + ")");
                selFromR = -1;
                selFromC = -1;
                moved = true;
            }
        }
    } else {
        char sym = charEngine->get_current_player().get_symbol();
        if (selectedGame == 0 || selectedGame == 3) sym = selectedCharInput;
        int targetR = (selectedGame == 1) ? 0 : clickedR;

        Move<char> m(targetR, clickedC, sym);
        if (charEngine->submit_move(m)) {
            if (selectedGame == 1) addLog(string(1, sym) + " -> Col " + to_string(clickedC));
            else addLog(string(1, sym) + " -> (" + to_string(clickedR) + "," + to_string(clickedC) + ")");
            moved = true;
        }
    }

    if (!moved) {
        statusText = "Invalid move! Try again.";
        InvalidateRect(hwnd, NULL, FALSE);
        return;
    }

    checkEndState(hwnd);

    if (isGameInProgress()) {
        if (isCurrentTurnAI()) {
            PlayerType curT = isNumericalGame() ? intEngine->get_current_player().get_type()
                                                : charEngine->get_current_player().get_type();
            statusText = (curT == PlayerType::RANDOM) ? "Bot is playing..." : "AI is thinking...";
            SetTimer(hwnd, 1, 250, NULL);
        } else {
            statusText = (selectedGame == 6) ? "Select your piece to move" : "Your Turn";
        }
    }
    InvalidateRect(hwnd, NULL, FALSE);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_SIZE: {
            winW = max(640, (int)LOWORD(lParam));
            winH = max(440, (int)HIWORD(lParam));
            updateEditBoxes();
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }

        case WM_KEYDOWN: {
            if (wParam == VK_F11 || (wParam == VK_ESCAPE && isFullscreen)) {
                toggleFullscreen(hwnd);
            }
            return 0;
        }

        case WM_CTLCOLOREDIT: {
            HDC hdcEdit = (HDC)wParam;
            SetTextColor(hdcEdit, COL_TEXT);
            SetBkColor(hdcEdit, COL_CARD);
            if (!hEditBrush) hEditBrush = CreateSolidBrush(COL_CARD);
            return (INT_PTR)hEditBrush;
        }

        case WM_TIMER: {
            if (wParam == 1 && isGameInProgress() && isCurrentTurnAI()) {
                KillTimer(hwnd, 1);
                PlayerType curT = isNumericalGame() ? intEngine->get_current_player().get_type()
                                                    : charEngine->get_current_player().get_type();
                string actor = (curT == PlayerType::RANDOM) ? "Bot" : "AI";

                if (isNumericalGame()) {
                    if (intEngine->step_ai()) addLog(actor + " played a number");
                } else {
                    if (charEngine->step_ai()) addLog(actor + " made a move");
                }
                checkEndState(hwnd);

                if (isGameInProgress()) {
                    if (isCurrentTurnAI()) {
                        PlayerType nextT = isNumericalGame() ? intEngine->get_current_player().get_type()
                                                             : charEngine->get_current_player().get_type();
                        statusText = (nextT == PlayerType::RANDOM) ? "Bot is playing..." : "AI is thinking...";
                        SetTimer(hwnd, 1, 300, NULL);
                    } else {
                        statusText = (selectedGame == 6) ? "Select your piece to move" : "Your Turn";
                    }
                }
                InvalidateRect(hwnd, NULL, FALSE);
            }
            return 0;
        }

        case WM_LBUTTONDOWN: {
            int mx = LOWORD(lParam);
            int my = HIWORD(lParam);
            POINT pt = { mx, my };

            if (currentScreen == SCREEN_MENU) {
                updateMenuRects();
                for (int i = 0; i < 11; i++) {
                    if (PtInRect(&gameCardRects[i], pt)) {
                        selectedGame = i;
                        InvalidateRect(hwnd, NULL, FALSE);
                        return 0;
                    }
                }

                for (int k = 0; k < 3; k++) {
                    if (PtInRect(&p1OptRects[k], pt)) {
                        p1Type = indexToPlayerType(k);
                        InvalidateRect(hwnd, NULL, FALSE);
                        return 0;
                    }
                    if (PtInRect(&p2OptRects[k], pt)) {
                        p2Type = indexToPlayerType(k);
                        InvalidateRect(hwnd, NULL, FALSE);
                        return 0;
                    }
                }

                RECT btnStart = getStartMatchRect();
                if (PtInRect(&btnStart, pt)) {
                    startSelectedGame(hwnd, true);
                    return 0;
                }
            } else {
                RECT btnR = getRestartRect();
                if (PtInRect(&btnR, pt)) {
                    startSelectedGame(hwnd, false);
                    return 0;
                }
                RECT btnM = getMenuRect();
                if (PtInRect(&btnM, pt)) {
                    KillTimer(hwnd, 1);
                    currentScreen = SCREEN_MENU;
                    updateEditBoxes();
                    InvalidateRect(hwnd, NULL, FALSE);
                    return 0;
                }
                handleBoardClick(hwnd, mx, my);
            }
            return 0;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            HDC memDC = CreateCompatibleDC(hdc);
            HBITMAP memBmp = CreateCompatibleBitmap(hdc, winW, winH);
            HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

            RECT full = { 0, 0, winW, winH };
            HBRUSH bgBrush = CreateSolidBrush(COL_BG);
            FillRect(memDC, &full, bgBrush);
            DeleteObject(bgBrush);

            if (currentScreen == SCREEN_MENU) {
                drawMainMenu(memDC);
            } else {
                drawGameBoard(memDC);
                drawSidebar(memDC);
            }

            BitBlt(hdc, 0, 0, winW, winH, memDC, 0, 0, SRCCOPY);

            SelectObject(memDC, oldBmp);
            DeleteObject(memBmp);
            DeleteDC(memDC);
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_DESTROY:
            KillTimer(hwnd, 1);
            if (hEditFont) DeleteObject(hEditFont);
            if (hEditBrush) DeleteObject(hEditBrush);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    const char CLASS_NAME[] = "CS213BoardGamesWin32";

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_HAND);

    RegisterClassA(&wc);

    RECT wr = { 0, 0, BASE_W, BASE_H };
    AdjustWindowRect(&wr, WS_OVERLAPPEDWINDOW, FALSE);

    HWND hwnd = CreateWindowExA(
        0, CLASS_NAME, "CS213 Board Game Suite - Native Win32 GUI",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, CW_USEDEFAULT, wr.right - wr.left, wr.bottom - wr.top,
        NULL, NULL, hInstance, NULL
    );

    if (!hwnd) return 0;

    hEditP1 = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "Player 1",
                              WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                              0, 0, 100, 25, hwnd, (HMENU)101, hInstance, NULL);
    hEditP2 = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "Player 2",
                              WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                              0, 0, 100, 25, hwnd, (HMENU)102, hInstance, NULL);
    SendMessage(hEditP1, EM_SETLIMITTEXT, 18, 0);
    SendMessage(hEditP2, EM_SETLIMITTEXT, 18, 0);

    ShowWindow(hwnd, SW_SHOWMAXIMIZED);
    updateEditBoxes();

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}