#include <iostream>
#include <string>

using namespace std;

const int MAX = 10;

class Solution {
public:
    bool isSafe(string board[], int row, int col, int n) {
        // Horizontal
        for (int j = 0; j < n; j++) {
            if (board[row][j] == 'Q') return false;
        }
        // Vertical
        for (int j = 0; j < n; j++) {
            if (board[j][col] == 'Q') return false;
        }
        // Left diagonal
        for (int i = row, j = col; i >= 0 && j >= 0; i--, j--) {
            if (board[i][j] == 'Q') return false;
        }
        // Right diagonal
        for (int i = row, j = col; i >= 0 && j < n; i--, j++) {
            if (board[i][j] == 'Q') return false;
        }
        return true;
    }

    void backtrack(string board[], int row, int n, string ans[][MAX], int& count) {
        if (row == n) {
            for (int i = 0; i < n; i++) {
                ans[count][i] = board[i];
            }
            count++;
            return;
        }

        for (int j = 0; j < n; j++) {
            if (isSafe(board, row, j, n)) {
                board[row][j] = 'Q';
                backtrack(board, row + 1, n, ans, count);
                board[row][j] = '.';
            }
        }
    }

    int solveNQueens(int n, string ans[][MAX]) {
        string board[MAX];
        for (int i = 0; i < n; i++) {
            board[i] = string(n, '.');
        }
        int count = 0;
        backtrack(board, 0, n, ans, count);
        return count;
    }
};

int main() {
    Solution sol;
    int n = 4;
    string ans[100][MAX];

    int total = sol.solveNQueens(n, ans);

    for (int k = 0; k < total; k++) {
        cout << "Solution " << k + 1 << ":" << endl;
        for (int i = 0; i < n; i++) {
            cout << ans[k][i] << endl;
        }
        cout << endl;
    }

    return 0;
}
