#include <iostream>
#include <SFML/Graphics.hpp>
#include "snake.hpp"
// #include "input.hpp"

void placeFood() {};

int main() {
  auto window = sf::RenderWindow(sf::VideoMode({1920u, 1080u}), "Snake game");
  window.setFramerateLimit(144);
  constexpr float tileSize = 20.f;  // N pixels per grid cell

  // InputHandler inputHandler;

  Snake snake;
  snake.append(sf::Vector2i(1, 1));
  snake.append(sf::Vector2i(1, 2));
  snake.append(sf::Vector2i(1, 3));

  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }

    window.clear();

    // DRAW STUFF HERE
    snake.traverse([&window, tileSize](const sf::Vector2i& pos) {
      sf::RectangleShape rect(sf::Vector2f(tileSize, tileSize));
      rect.setOutlineThickness(2.f);
      // rect.setOutlineColor(sf::Color(250, 150, 100, 127));
      rect.setOutlineColor(sf::Color::White);
      rect.setFillColor(sf::Color::Green);
      rect.setPosition(sf::Vector2f(pos.x * tileSize, pos.y * tileSize));
      window.draw(rect);
    });

    window.display();
  }
}
