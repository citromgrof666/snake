#include "inputBindings.hpp"

void bindSnakeControls(InputHandler& input, sf::Vector2i& direction) {
  static const std::unordered_map<sf::Keyboard::Key, sf::Vector2i> keyDir = {
      {sf::Keyboard::Up, {0, -1}},
      {sf::Keyboard::Down, {0, 1}},
      {sf::Keyboard::Left, {-1, 0}},
      {sf::Keyboard::Right, {1, 0}}};

  for (const auto& [key, dir] : keyDir) {
    input.bindKey(key, [&direction, dir]() {
      // prevent reversing
      if (direction + dir != sf::Vector2i(0, 0)) direction = dir;
    });
  }
}
