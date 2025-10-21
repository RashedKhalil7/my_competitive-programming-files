#include <SFML/Graphics.hpp>

const int windowWidth = 800;
const int windowHeight = 600;
const int blockSize = 20;

int main() {
    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Snake Game");

    // Snake head
    sf::RectangleShape snake(sf::Vector2f(blockSize, blockSize));
    snake.setFillColor(sf::Color::Green);
    snake.setPosition(windowWidth / 2, windowHeight / 2);

    // Movement
    sf::Vector2f direction(0, 0);

    sf::Clock clock;
    float moveDelay = 0.1f; // seconds
    float timer = 0.0f;

    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        timer += deltaTime;

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Arrow key input
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            direction = sf::Vector2f(0, -blockSize);
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            direction = sf::Vector2f(0, blockSize);
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            direction = sf::Vector2f(-blockSize, 0);
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            direction = sf::Vector2f(blockSize, 0);

        // Move snake every moveDelay seconds
        if (timer >= moveDelay) {
            snake.move(direction);
            timer = 0.0f;
        }

        // Draw
        window.clear();
        window.draw(snake);
        window.display();
    }

    return 0;
}
