#include "inputBindings.hpp"

void bindSnakeControls(InputHandler& input, sf::Vector2i& direction) {
  input.bindKey(sf::Keyboard::Up, [&direction]() {
    if (direction != sf::Vector2i(0, 1))
      direction = sf::Vector2i(0, -1);
  });

  input.bindKey(sf::Keyboard::Down, [&direction]() {
    if (direction != sf::Vector2i(0, -1))
      direction = sf::Vector2i(0, 1);
  });

  input.bindKey(sf::Keyboard::Left, [&direction]() {
    if (direction != sf::Vector2i(1, 0))
      direction = sf::Vector2i(-1, 0);
  });

  input.bindKey(sf::Keyboard::Right, [&direction]() {
    if (direction != sf::Vector2i(-1, 0))
      direction = sf::Vector2i(1, 0);
  });
}
