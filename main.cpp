// Tic-Tac-Toe AI (Minimax + Alpha-Beta Pruning)
// Build:  g++ -std=c++17 -O2 main.cpp -o game
// Play:   ./game
// Bench:  ./game --bench

#include <iostream>
#include <array>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <iomanip>
#include <string>
using namespace std;

const char HUMAN = 'X', AI = 'O', EMPTY = ' ';
using Board = array<char, 9>;

// 8 winning lines: rows, columns, diagonals
const int LINES[8][3] = {
    {0,1,2},{3,4,5},{6,7,8},
    {0,3,6},{1,4,7},{2,5,8},
    {0,4,8},{2,4,6}
};

long long nodes = 0;   // positions searched by the AI

// ---------- Board ----------

Board newBoard() {
    Board b;
    b.fill(EMPTY);
    return b;
}

void printBoard(const Board& b) {
    cout << "\n";
    for (int r = 0; r < 3; r++) {
        cout << " " << b[r*3] << " | " << b[r*3+1] << " | " << b[r*3+2] << "\n";
        if (r < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

// ---------- Game logic ----------

char winner(const Board& b) {
    for (auto& l : LINES) {
        if (b[l[0]] != EMPTY && b[l[0]] == b[l[1]] && b[l[1]] == b[l[2]])
            return b[l[0]];
    }
    return EMPTY;
}

bool isFull(const Board& b) {
    for (char c : b) if (c == EMPTY) return false;
    return true;
}

bool isOver(const Board& b) {
    return winner(b) != EMPTY || isFull(b);
}

vector<int> availableMoves(const Board& b) {
    vector<int> moves;
    for (int i = 0; i < 9; i++)
        if (b[i] == EMPTY) moves.push_back(i);
    return moves;
}

// ---------- Human move ----------

int getHumanMove(const Board& b) {
    while (true) {
        cout << "Your move (1-9): ";
        int n;
        if (!(cin >> n)) {
            if (cin.eof()) exit(0);
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input.\n";
            continue;
        }
        if (n >= 1 && n <= 9 && b[n-1] == EMPTY) return n - 1;
        cout << "Invalid move. Pick an empty cell 1-9.\n";
    }
}

int randomMove(const Board& b) {
    vector<int> m = availableMoves(b);
    return m[rand() % m.size()];
}

// ---------- Minimax (no pruning) ----------
// AI (O) = maximizer, Human (X) = minimizer

int minimax(Board& b, int depth, bool maximizing) {
    nodes++;

    char w = winner(b);
    if (w == AI)    return 10 - depth;
    if (w == HUMAN) return depth - 10;
    if (isFull(b))  return 0;

    if (maximizing) {
        int best = -1000;
        for (int m : availableMoves(b)) {
            b[m] = AI;
            best = max(best, minimax(b, depth + 1, false));
            b[m] = EMPTY;
        }
        return best;
    } else {
        int best = 1000;
        for (int m : availableMoves(b)) {
            b[m] = HUMAN;
            best = min(best, minimax(b, depth + 1, true));
            b[m] = EMPTY;
        }
        return best;
    }
}

// ---------- Minimax + Alpha-Beta Pruning ----------

int alphabeta(Board& b, int depth, bool maximizing, int alpha, int beta) {
    nodes++;

    char w = winner(b);
    if (w == AI)    return 10 - depth;
    if (w == HUMAN) return depth - 10;
    if (isFull(b))  return 0;

    if (maximizing) {
        int best = -1000;
        for (int m : availableMoves(b)) {
            b[m] = AI;
            best = max(best, alphabeta(b, depth + 1, false, alpha, beta));
            b[m] = EMPTY;
            alpha = max(alpha, best);
            if (beta <= alpha) break;      // prune
        }
        return best;
    } else {
        int best = 1000;
        for (int m : availableMoves(b)) {
            b[m] = HUMAN;
            best = min(best, alphabeta(b, depth + 1, true, alpha, beta));
            b[m] = EMPTY;
            beta = min(beta, best);
            if (beta <= alpha) break;      // prune
        }
        return best;
    }
}

int bestMove(Board& b) {
    nodes = 0;
    int bestScore = -1000, move = -1;
    for (int m : availableMoves(b)) {
        b[m] = AI;
        int score = alphabeta(b, 1, false, -1000, 1000);
        b[m] = EMPTY;
        if (score > bestScore) {
            bestScore = score;
            move = m;
        }
    }
    return move;
}

// ---------- Difficulty levels ----------
// 1 = easy (random), 2 = medium (50% random), 3 = hard (unbeatable)

int chooseMove(Board& b, int difficulty) {
    if (difficulty == 1) {
        nodes = 0;
        return randomMove(b);
    }
    if (difficulty == 2 && rand() % 2 == 0) {
        nodes = 0;
        return randomMove(b);
    }
    return bestMove(b);
}

// ---------- Benchmark ----------

void benchmarkPosition(const string& name, Board b) {
    nodes = 0;
    auto t1 = chrono::high_resolution_clock::now();
    for (int m : availableMoves(b)) {
        b[m] = AI;
        minimax(b, 1, false);
        b[m] = EMPTY;
    }
    auto t2 = chrono::high_resolution_clock::now();
    long long n1 = nodes;
    double ms1 = chrono::duration<double, milli>(t2 - t1).count();

    nodes = 0;
    t1 = chrono::high_resolution_clock::now();
    for (int m : availableMoves(b)) {
        b[m] = AI;
        alphabeta(b, 1, false, -1000, 1000);
        b[m] = EMPTY;
    }
    t2 = chrono::high_resolution_clock::now();
    long long n2 = nodes;
    double ms2 = chrono::duration<double, milli>(t2 - t1).count();

    double reduction = 100.0 * (1.0 - (double)n2 / n1);

    cout << left << setw(28) << name
         << right << setw(10) << n1 << setw(12) << n2
         << setw(9) << fixed << setprecision(1) << reduction << "%\n";
    cout << left << setw(28) << "  time (ms)"
         << right << setw(10) << setprecision(3) << ms1
         << setw(12) << ms2 << "\n";
}

void runBenchmark() {
    cout << left << setw(28) << "Position"
         << right << setw(10) << "Minimax" << setw(12) << "AlphaBeta"
         << setw(11) << "Reduction" << "\n";

    Board empty = newBoard();
    benchmarkPosition("Empty board (AI to move)", empty);

    Board corner = newBoard();
    corner[0] = HUMAN;
    benchmarkPosition("After X in corner", corner);

    Board center = newBoard();
    center[4] = HUMAN;
    benchmarkPosition("After X in center", center);
}

// ---------- Main ----------

int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "--bench") {
        runBenchmark();
        return 0;
    }

    srand(time(nullptr));

    int difficulty = 0;
    while (difficulty < 1 || difficulty > 3) {
        cout << "Difficulty (1 = easy, 2 = medium, 3 = hard): ";
        if (!(cin >> difficulty)) {
            if (cin.eof()) return 0;
            cin.clear();
            cin.ignore(1000, '\n');
            difficulty = 0;
        }
    }

    Board board = newBoard();
    bool humanTurn = true;

    cout << "=== Tic-Tac-Toe ===\nCells are numbered 1-9, left to right, top to bottom.\n";
    printBoard(board);

    while (!isOver(board)) {
        if (humanTurn) {
            board[getHumanMove(board)] = HUMAN;
        } else {
            int m = chooseMove(board, difficulty);
            board[m] = AI;
            cout << "AI plays " << m + 1 << " (searched " << nodes << " positions)\n";
        }
        printBoard(board);
        humanTurn = !humanTurn;
    }

    char w = winner(board);
    if (w == HUMAN) cout << "You win!\n";
    else if (w == AI) cout << "AI wins!\n";
    else cout << "Draw!\n";
    return 0;
}