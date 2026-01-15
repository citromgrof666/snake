#include "inputBindings.hpp"

void bindSnakeControls(InputHandler& input, sf::Vector2i& nextDirection, const sf::Vector2i& currentDirection) {
  static const std::unordered_map<sf::Keyboard::Key, sf::Vector2i> keyDir = {
      {sf::Keyboard::Up, {0, -1}},
      {sf::Keyboard::Down, {0, 1}},
      {sf::Keyboard::Left, {-1, 0}},
      {sf::Keyboard::Right, {1, 0}}};

  for (const auto& [key, dir] : keyDir) {
    input.bindKey(key, [&nextDirection, &currentDirection, dir]() {
      // prevent reversing
      if (currentDirection + dir != sf::Vector2i(0, 0)) {
        nextDirection = dir;
      }
    });
  }
}
