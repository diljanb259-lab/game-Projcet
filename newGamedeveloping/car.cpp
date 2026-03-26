#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>

using namespace sf;

int main()
{
    srand(time(0));

    RenderWindow window(VideoMode(400, 600), "Car Game");
    window.setFramerateLimit(60);

    // ----- PLAYER CAR -----
    RectangleShape player(Vector2f(50, 100));
    player.setFillColor(Color::Blue);
    player.setPosition(175, 480);

    // ----- ENEMY CAR -----
    RectangleShape enemy(Vector2f(50, 100));
    enemy.setFillColor(Color::Red);
    enemy.setPosition(rand() % 350, -120);

    float enemySpeed = 5.0f;
    bool gameOver = false;

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }

        // ----- INPUT -----
        if (!gameOver)
        {
            if (Keyboard::isKeyPressed(Keyboard::Left) && player.getPosition().x > 0)
                player.move(-6, 0);

            if (Keyboard::isKeyPressed(Keyboard::Right) && player.getPosition().x < 350)
                player.move(6, 0);
        }

        // ----- ENEMY MOVE -----
        if (!gameOver)
        {
            enemy.move(0, enemySpeed);

            if (enemy.getPosition().y > 600)
            {
                enemy.setPosition(rand() % 350, -120);
            }
        }

        // ----- COLLISION -----
        if (player.getGlobalBounds().intersects(enemy.getGlobalBounds()))
        {
            gameOver = true;
            player.setFillColor(Color::Yellow); // show crash
        }

        // ----- DRAW -----
        window.clear(Color(50, 50, 50)); // road color

        window.draw(player);
        window.draw(enemy);

        window.display();
    }

    return 0;
}
