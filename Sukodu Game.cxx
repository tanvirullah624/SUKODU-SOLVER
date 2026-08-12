#include <iostream>
using namespace std;

const int N = 9;

// Sudoku with 12 empty cells for the user to solve.
int board[N][N] = {
    {5, 3, 0, 6, 7, 8, 9, 0, 2},
    {6, 7, 2, 0, 9, 5, 3, 4, 8},
    {1, 9, 0, 3, 4, 2, 0, 6, 7},

    {8, 5, 9, 7, 0, 1, 4, 0, 3},
    {4, 0, 6, 8, 5, 3, 0, 9, 1},
    {7, 1, 3, 0, 2, 4, 8, 5, 0},

    {9, 6, 0, 5, 3, 7, 2, 8, 4},
    {2, 8, 7, 4, 0, 9, 6, 3, 5},
    {0, 4, 5, 2, 8, 6, 1, 0, 9}
};

int original[N][N] = {
    {5, 3, 0, 6, 7, 8, 9, 0, 2},
    {6, 7, 2, 0, 9, 5, 3, 4, 8},
    {1, 9, 0, 3, 4, 2, 0, 6, 7},

    {8, 5, 9, 7, 0, 1, 4, 0, 3},
    {4, 0, 6, 8, 5, 3, 0, 9, 1},
    {7, 1, 3, 0, 2, 4, 8, 5, 0},

    {9, 6, 0, 5, 3, 7, 2, 8, 4},
    {2, 8, 7, 4, 0, 9, 6, 3, 5},
    {0, 4, 5, 2, 8, 6, 1, 0, 9}
};

void printBoard()
{
    cout << "\n        1 2 3   4 5 6   7 8 9\n";
    cout << "      +-------+-------+-------+\n";

    for (int r = 0; r < N; r++)
    {
        cout << "  " << r + 1 << "   | ";

        for (int c = 0; c < N; c++)
        {
            if (board[r][c] == 0)
                cout << ". ";
            else
                cout << board[r][c] << " ";

            if ((c + 1) % 3 == 0)
                cout << "| ";
        }

        cout << "\n";

        if ((r + 1) % 3 == 0)
            cout << "      +-------+-------+-------+\n";
    }
}

bool isSafe(int row, int col, int num)
{
    for (int c = 0; c < N; c++)
        if (c != col && board[row][c] == num)
            return false;

    for (int r = 0; r < N; r++)
        if (r != row && board[r][col] == num)
            return false;

    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int r = startRow; r < startRow + 3; r++)
        for (int c = startCol; c < startCol + 3; c++)
            if ((r != row || c != col) && board[r][c] == num)
                return false;

    return true;
}

bool isComplete()
{
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            if (board[r][c] == 0)
                return false;

    return true;
}

bool checkSolution()
{
    if (!isComplete())
        return false;

    for (int r = 0; r < N; r++)
    {
        for (int c = 0; c < N; c++)
        {
            int value = board[r][c];
            board[r][c] = 0;

            if (!isSafe(r, c, value))
            {
                board[r][c] = value;
                return false;
            }

            board[r][c] = value;
        }
    }

    return true;
}

void resetGame()
{
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            board[r][c] = original[r][c];
}

// Automatically asks only for empty cells.
// User does NOT enter row/column separately.
void enterNumbers()
{
    for (int r = 0; r < N; r++)
    {
        for (int c = 0; c < N; c++)
        {
            if (original[r][c] == 0)
            {
                int number;

                while (true)
                {
                    cout << "\nRow " << r + 1
                         << ", Column " << c + 1
                         << " -> Enter number (1-9): ";

                    cin >> number;

                    if (number < 1 || number > 9)
                    {
                        cout << "Invalid! Enter a number from 1 to 9.\n";
                        continue;
                    }

                    if (!isSafe(r, c, number))
                    {
                        cout << "Wrong move! Try another number.\n";
                        continue;
                    }

                    board[r][c] = number;
                    break;
                }

                printBoard();
            }
        }
    }
}

int main()
{
    int choice;

    cout << "========================================\n";
    cout << "          SUDOKU USER SOLVER\n";
    cout << "========================================\n";
    cout << "There are 12 empty cells to solve.\n";
    cout << "Fill them yourself!\n";

    while (true)
    {
        printBoard();

        cout << "\n========================================\n";
        cout << "                 MENU\n";
        cout << "========================================\n";
        cout << "1. Enter Number\n";
        cout << "2. Check My Solution\n";
        cout << "3. Reset Game\n";
        cout << "4. Exit\n";
        cout << "========================================\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            enterNumbers();
        }
        else if (choice == 2)
        {
            if (!isComplete())
            {
                cout << "\nKeep solving! Some cells are still empty.\n";
            }
            else if (checkSolution())
            {
                cout << "\n========================================\n";
                cout << "       CONGRATULATIONS!\n";
                cout << "       SUDOKU SOLVED CORRECTLY!\n";
                cout << "========================================\n";
                printBoard();
            }
            else
            {
                cout << "\nSome numbers are wrong. Try again!\n";
            }
        }
        else if (choice == 3)
        {
            resetGame();
            cout << "\nGame reset successfully!\n";
        }
        else if (choice == 4)
        {
            cout << "\nThanks for playing!\n";
            break;
        }
        else
        {
            cout << "\nInvalid choice! Please select 1-4.\n";
        }
    }

    return 0;
}
