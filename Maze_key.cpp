
#include <iostream>
using namespace std;

bool isSafe(int maze[][4], int row, int col, int N, int sol[][4])
{
    return (row >= 0 && row < N &&
            col >= 0 && col < N &&
            (maze[row][col] == 1 || maze[row][col] == 2) &&
            sol[row][col] == 0);
}

bool solveMaze(int maze[][4], int x, int y, int N, int sol[][4])
{
    // Check if key is found
    if (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 2)
    {
        sol[x][y] = 1;
        return true;
    }

    if (isSafe(maze, x, y, N, sol))
    {
        sol[x][y] = 1;

        // Down
        if (solveMaze(maze, x + 1, y, N, sol))
            return true;

        // Right
        if (solveMaze(maze, x, y + 1, N, sol))
            return true;

        // Up
        if (solveMaze(maze, x - 1, y, N, sol))
            return true;

        // Left
        if (solveMaze(maze, x, y - 1, N, sol))
            return true;

        // Backtracking
        sol[x][y] = 0;
    }

    return false;
}

int main()
{
    int N = 4;

    int maze[4][4] =
    {
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 2, 1}
    };

    int sol[4][4] = {0};

    if (solveMaze(maze, 0, 0, N, sol))
    {
        cout << "Key Found!\n";

        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
                cout << sol[i][j] << " ";

            cout << endl;
        }
    }
    else
    {
        cout << "Key Not Found!";
    }

    return 0;
}
