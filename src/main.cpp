#include <iostream>
#include <SFML/Graphics.hpp>
#include "snake.hpp"
// #include "input.hpp"

void placeFood() {};

int main() {
  auto window = sf::RenderWindow(sf::VideoMode({1920u, 1080u}), "Snake game");
  window.setFramerateLimit(144);

  // InputHandler inputHandler;

  Snake snake;
  snake.append(sf::Vector2i(1, 2));
  snake.append(sf::Vector2i(3, 4));
  snake.append(sf::Vector2i(5, 6));
  snake.traverse([](const sf::Vector2i& pos) {
    std::cout << "(" << pos.x << "," << pos.y << ") ";
  });
  std::cout << "\n";
  return 0;

  sf::CircleShape shape(50.f);
  shape.setPosition(sf::Vector2f(50.f, 200.f));

  // set the shape color to green
  shape.setFillColor(sf::Color(100, 250, 50));

  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }

    window.clear();
    window.draw(shape);
    window.display();
  }
}
