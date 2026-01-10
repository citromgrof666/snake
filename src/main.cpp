#include <iostream>
#include <SFML/Graphics.hpp>
#include "snake.hpp"
#include "input.hpp"
#include "inputBindings.hpp"

void placeFood() {};
void printSnakePositions(const Snake& snake) {
  std::cout << "Snake positions: ";
  snake.traverse([](const sf::Vector2i& pos) {
    std::cout << "(" << pos.x << "," << pos.y << ") ";
  });
  std::cout << std::endl;
}

int main() {
  // GRAPHICS
  constexpr uint WINDOW_SIZE_X = 1920u;
  constexpr uint WINDOW_SIZE_Y = 1080u;
  constexpr float tileSize = 50.f;  // N pixels per grid cell
  auto window = sf::RenderWindow(sf::VideoMode({WINDOW_SIZE_X, WINDOW_SIZE_Y}), "Snake game");
  window.setFramerateLimit(144);

  // INPUT
  sf::Vector2i direction(0, 1);  // initial snake direction
  InputHandler inputHandler;
  bindSnakeControls(inputHandler, direction);

  // BACKEND
  Snake snake;
  snake.append(sf::Vector2i((WINDOW_SIZE_X / 2) / tileSize, (WINDOW_SIZE_Y / 2) / tileSize));
  sf::Clock clock;
  sf::Time moveInterval = sf::seconds(0.2f);
  sf::Time timeSinceLastMove = sf::Time::Zero;

  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }
    // Time
    sf::Time dt = clock.restart();
    timeSinceLastMove += dt;

    // Input
    inputHandler.update();

    // Movement
    if (timeSinceLastMove >= moveInterval) {
      snake.move(direction);
      timeSinceLastMove = sf::Time::Zero;  // reset timer
    }

    window.clear();

    // DRAW STUFF HERE
    printSnakePositions(snake);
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
