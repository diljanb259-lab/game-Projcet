#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace sf;
using namespace std;

int main()
{
    srand(time(0));

    RenderWindow window(VideoMode(400, 400), "Snake Game");
    window.setFramerateLimit(10);

    const int SIZE = 20;

    Vector2f food(200, 200);
    vector<Vector2f> snake;
    snake.push_back(Vector2f(100, 100));

    Vector2f dir(0, 0); // STOP at start

    RectangleShape block(Vector2f(SIZE, SIZE));
    block.setFillColor(Color::Green);

    RectangleShape foodBlock(Vector2f(SIZE, SIZE));
    foodBlock.setFillColor(Color::Red);

    bool gameOver = false;

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }

        // -------- INPUT --------
        if (Keyboard::isKeyPressed(Keyboard::Up) && dir.y == 0)
            dir = {0, -SIZE};
        if (Keyboard::isKeyPressed(Keyboard::Down) && dir.y == 0)
            dir = {0, SIZE};
        if (Keyboard::isKeyPressed(Keyboard::Left) && dir.x == 0)
            dir = {-SIZE, 0};
        if (Keyboard::isKeyPressed(Keyboard::Right) && dir.x == 0)
            dir = {SIZE, 0};

        if (!gameOver)
        {
            // -------- MOVE SNAKE --------
            for (int i = snake.size() - 1; i > 0; i--)
                snake[i] = snake[i - 1];

            snake[0] += dir;

            // -------- FOOD COLLISION --------
            if (snake[0] == food)
            {
                snake.push_back(snake.back());
                food.x = (rand() % 20) * SIZE;
                food.y = (rand() % 20) * SIZE;
            }

            // -------- WALL COLLISION --------
            if (snake[0].x < 0 || snake[0].x >= 400 ||
                snake[0].y < 0 || snake[0].y >= 400)
            {
                gameOver = true;
            }

            // -------- SELF COLLISION --------
            for (int i = 1; i < snake.size(); i++)
            {
                if (snake[0] == snake[i])
                {
                    gameOver = true;
                    break;
                }
            }
        }

        // -------- DRAW --------
        window.clear(Color::Black);

        for (auto s : snake)
        {
            block.setPosition(s);
            window.draw(block);
        }

        foodBlock.setPosition(food);
        window.draw(foodBlock);

        window.display();
    }

    return 0;
}
