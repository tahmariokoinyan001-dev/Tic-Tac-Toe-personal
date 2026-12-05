#include "raylib.h"
#include <string>

using namespace std;

class Player
{
private:
    char symbol;
    string name;

public:
    Player(char sym = 'X', string n = "Player X")
        : symbol(sym), name(n) {
    }

    char getSymbol() const { return symbol; }
    string getName() const { return name; }
};

class Board
{
private:
    char grid[3][3];
    int filledCells;

public:
    Board() : filledCells(0)
    {
        for (int r = 0; r < 3; r++)
        {
            for (int c = 0; c < 3; c++)
            {
                grid[r][c] = ' ';
            }
        }
    }

    bool isValidMove(int row, int col) const
    {
        return row >= 0 &&
            row < 3 &&
            col >= 0 &&
            col < 3 &&
            grid[row][col] == ' ';
    }

    void makeMove(int row, int col, char symbol)
    {
        if (isValidMove(row, col))
        {
            grid[row][col] = symbol;
            filledCells++;
        }
    }

    bool checkWin(char symbol) const
    {
        for (int i = 0; i < 3; i++)
        {
            if (grid[i][0] == symbol &&
                grid[i][1] == symbol &&
                grid[i][2] == symbol)
            {
                return true;
            }

            if (grid[0][i] == symbol &&
                grid[1][i] == symbol &&
                grid[2][i] == symbol)
            {
                return true;
            }
        }

        if (grid[0][0] == symbol &&
            grid[1][1] == symbol &&
            grid[2][2] == symbol)
        {
            return true;
        }

        if (grid[0][2] == symbol &&
            grid[1][1] == symbol &&
            grid[2][0] == symbol)
        {
            return true;
        }

        return false;
    }

    bool isFull() const
    {
        return filledCells == 9;
    }

    void draw() const
    {
        const int CELL = 200;

        DrawLine(CELL, 0, CELL, 600, BLACK);
        DrawLine(CELL * 2, 0, CELL * 2, 600, BLACK);

        DrawLine(0, CELL, 600, CELL, BLACK);
        DrawLine(0, CELL * 2, 600, CELL * 2, BLACK);

        for (int row = 0; row < 3; row++)
        {
            for (int col = 0; col < 3; col++)
            {
                int x = col * CELL;
                int y = row * CELL;

                if (grid[row][col] == 'X')
                {
                    DrawLine(x + 40, y + 40,
                        x + 160, y + 160,
                        RED);

                    DrawLine(x + 160, y + 40,
                        x + 40, y + 160,
                        RED);
                }

                if (grid[row][col] == 'O')
                {
                    DrawCircleLines(x + 100,
                        y + 100,
                        60,
                        BLUE);
                }
            }
        }
    };
};

class TicTacToe
{
private:
    Board board;
    Player players[2];
    int currentPlayer;
    bool gameOver;
    string winnerText;

public:
    TicTacToe()
    {
        players[0] = Player('X', "Player X");
        players[1] = Player('O', "Player O");

        currentPlayer = 0;
        gameOver = false;
        winnerText = "";
    }

    Player& getCurrentPlayer()
    {
        return players[currentPlayer];
    }

    void switchTurn()
    {
        currentPlayer = (currentPlayer + 1) % 2;
    }

    void update()
    {
        if (gameOver)
            return;

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Vector2 mouse = GetMousePosition();

            int col = mouse.x / 200;
            int row = mouse.y / 200;

            if (board.isValidMove(row, col))
            {
                board.makeMove(
                    row,
                    col,
                    getCurrentPlayer().getSymbol()
                );

                if (board.checkWin(
                    getCurrentPlayer().getSymbol()))
                {
                    winnerText =
                        getCurrentPlayer().getName() +
                        " Wins!";
                    gameOver = true;
                }
                else if (board.isFull())
                {
                    winnerText = "Draw Game!";
                    gameOver = true;
                }
                else
                {
                    switchTurn();
                }
            }
        }
    }

    void draw()
    {
        board.draw();

        DrawRectangle(0, 600, 600, 100, LIGHTGRAY);

        if (!gameOver)
        {
            string turn =
                "Turn: " + getCurrentPlayer().getName();

            DrawText(
                turn.c_str(),
                20,
                630,
                30,
                BLACK
            );
        }
        else
        {
            DrawText(
                winnerText.c_str(),
                20,
                630,
                35,
                RED
            );
        }
    }
};

int main()
{
    const int screenWidth = 600;
    const int screenHeight = 700;

    InitWindow(
        screenWidth,
        screenHeight,
        "Raylib Tic Tac Toe"
    );

    SetTargetFPS(60);

    TicTacToe game;

    while (!WindowShouldClose())
    {
        game.update();

        BeginDrawing();

        ClearBackground(RAYWHITE);

        game.draw();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
