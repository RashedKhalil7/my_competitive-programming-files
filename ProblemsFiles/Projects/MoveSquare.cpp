#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Move the Square");

    // Create a square (50x50)
    sf::RectangleShape square(sf::Vector2f(50.f, 50.f));
    square.setFillColor(sf::Color::Green);
    square.setPosition(375.f, 275.f); // center-ish

    float speed = 0.0001f;

    // Game loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Movement
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            square.move(-speed, 0);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            square.move(speed, 0);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            square.move(0, -speed);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            square.move(0, speed);

        // Render
        window.clear(sf::Color::Black);
        window.draw(square);
        window.display();
    }

    return 0;
}
