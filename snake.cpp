#include <ncurses.h>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <unistd.h> // for usleep

using namespace std;

bool gameOver;
int width = 20, height = 20;
int x, y, fruitX, fruitY, score;
vector<int> tailX, tailY;
int nTail;
enum eDirection
{
    STOP = 0,
    LEFT,
    RIGHT,
    UP,
    DOWN
};
eDirection dir;

void Setup()
{
    initscr();   // initialize screen
    curs_set(0); // hide cursor
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
    nTail = 0;
}

void Draw()
{
    clear();
    for (int i = 0; i < width + 2; i++)
        printw("#");
    printw("\n");

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (j == 0)
                printw("#");
            if (i == y && j == x)
                printw("O");
            else if (i == fruitY && j == fruitX)
                printw("F");
            else
            {
                bool printed = false;
                for (int k = 0; k < nTail; k++)
                {
                    if (tailX[k] == j && tailY[k] == i)
                    {
                        printw("o");
                        printed = true;
                    }
                }
                if (!printed)
                    printw(" ");
            }
            if (j == width - 1)
                printw("#");
        }
        printw("\n");
    }

    for (int i = 0; i < width + 2; i++)
        printw("#");
    printw("\nScore: %d\n", score);
    refresh();
}

void Input()
{
    int ch = getch();
    switch (ch)
    {
    case 'a':
        dir = LEFT;
        break;
    case 'd':
        dir = RIGHT;
        break;
    case 'w':
        dir = UP;
        break;
    case 's':
        dir = DOWN;
        break;
    case 'x':
        gameOver = true;
        break;
    }
}

void Logic()
{
    int prevX = x, prevY = y;
    int prev2X, prev2Y;
    if (nTail > 0)
    {
        prev2X = tailX[0];
        prev2Y = tailY[0];
        tailX[0] = x;
        tailY[0] = y;
        for (int i = 1; i < nTail; i++)
        {
            int tempX = tailX[i];
            int tempY = tailY[i];
            tailX[i] = prev2X;
            tailY[i] = prev2Y;
            prev2X = tempX;
            prev2Y = tempY;
        }
    }

    switch (dir)
    {
    case LEFT:
        x--;
        break;
    case RIGHT:
        x++;
        break;
    case UP:
        y--;
        break;
    case DOWN:
        y++;
        break;
    default:
        break;
    }

    if (x >= width)
        x = 0;
    else if (x < 0)
        x = width - 1;
    if (y >= height)
        y = 0;
    else if (y < 0)
        y = height - 1;

    for (int i = 0; i < nTail; i++)
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;

    if (x == fruitX && y == fruitY)
    {
        score += 10;
        fruitX = rand() % width;
        fruitY = rand() % height;
        tailX.push_back(0);
        tailY.push_back(0);
        nTail++;
    }
}

int main()
{
    Setup();
    while (!gameOver)
    {
        Draw();
        Input();
        Logic();
        usleep(100000); // 0.1 sec
    }
    endwin(); // close ncurses
    cout << "Game Over! Your score: " << score << endl;
    return 0;
}
