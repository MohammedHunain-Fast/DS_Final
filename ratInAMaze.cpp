#include <iostream>
#include <string>

using namespace std;

const int N = 4;

void backtrack(int maze[N][N], int row, int col, string ans[], int& count, string path, bool key) {
    if (row < 0 || col < 0 || row >= N || col >= N || maze[row][col] == 0 || maze[row][col] == -1) return;
    if (maze[row][col] == 2) key = true;
    if (row == N - 1 && col == N - 1) {
        if (key) {
            ans[count++] = path;
        }
        return;
    }
    int ogVal = maze[row][col];
    maze[row][col] = -1;
    backtrack(maze, row + 1, col, ans, count, path + 'D', key);
    backtrack(maze, row - 1, col, ans, count, path + 'U', key);
    backtrack(maze, row, col - 1, ans, count, path + 'L', key);
    backtrack(maze, row, col + 1, ans, count, path + 'R', key);
    maze[row][col] = ogVal;
}

int solveMaze(int maze[N][N], string ans[]) {
    int count = 0;
    string path = "";
    bool key = false;
    backtrack(maze, 0, 0, ans, count, path, key);
    return count;
}

int main() {
    int maze[N][N] = {
        {1, 0, 0, 0},
        {1, 2, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 1}
    };

    string ans[100];
    int totalPaths = solveMaze(maze, ans);

    for (int i = 0; i < totalPaths; i++) {
        cout << ans[i] << endl;
    }
    return 0;
}
