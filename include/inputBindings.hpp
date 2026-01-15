#pragma once
#include "input.hpp"
#include <SFML/System/Vector2.hpp>

void bindSnakeControls(InputHandler& input, sf::Vector2i& nextDirection, const sf::Vector2i& currentDirection);
