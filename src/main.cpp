#include <SFML/System/Vector2.hpp>
#include <iostream>
#include <SFML/Graphics.hpp>
#include "snake.hpp"
#include "input.hpp"
#include "inputBindings.hpp"
#include <random>

sf::Vector2i placeFood(const unsigned int& gridCols, const unsigned int& gridRows) {
  static std::random_device rd;
  static std::mt19937 gen(rd());
  std::uniform_int_distribution<> xDist(0, gridCols - 1);
  std::uniform_int_distribution<> yDist(0, gridRows - 1);

  return sf::Vector2i(xDist(gen), yDist(gen));
}

void printSnakePositions(const Snake& snake) {
  std::cout << "Snake positions: ";
  snake.traverse([](const sf::Vector2i& pos) {
    std::cout << "(" << pos.x << "," << pos.y << ") ";
  });
  std::cout << std::endl;
}

bool gameOver(sf::RenderWindow& window, unsigned int score, const sf::Font& font) {
  sf::Text text(font);
  text.setCharacterSize(60);
  text.setFillColor(sf::Color::Red);
  text.setString(
      "GAME OVER\n SCORE: " + std::to_string(score) +
      "\nPress Enter to play again or Esc to quit");

  auto rect = text.getLocalBounds();
  text.setOrigin(sf::Vector2f(rect.position.x + rect.size.x / 2.f, rect.position.y + rect.size.y / 2.f));
  text.setPosition(sf::Vector2f(window.getSize().x / 2.f, window.getSize().y / 2.f));

  while (window.isOpen()) {
    while (auto eventOpt = window.pollEvent()) {
      const sf::Event& event = *eventOpt;

      if (event.is<sf::Event::Closed>()) {
        window.close();
        return false;
      }

      if (const auto* keyEvent = event.getIf<sf::Event::KeyPressed>()) {
        if (keyEvent->code == sf::Keyboard::Key::Enter)
          return true;

        if (keyEvent->code == sf::Keyboard::Key::Escape)
          return false;
      }
    }

    window.clear(sf::Color::Black);
    window.draw(text);
    window.display();
  }

  return false;
}

int main() {
  /* FRONTEND */
  constexpr unsigned int WINDOW_SIZE_X = 1920u;
  constexpr unsigned int WINDOW_SIZE_Y = 1080u;
  constexpr float tileSize = 50.f;  // N pixels per grid cell
  constexpr unsigned int cols = WINDOW_SIZE_X / tileSize;
  constexpr unsigned int rows = WINDOW_SIZE_Y / tileSize;

  auto window = sf::RenderWindow(sf::VideoMode({WINDOW_SIZE_X, WINDOW_SIZE_Y}), "Snake game");
  window.setFramerateLimit(144);

  sf::Font font;
  if (!font.openFromFile("resources/NotoMono-Regular.ttf")) {
    std::cerr << "Failed to load font!" << std::endl;
    return -1;
  }
  sf::Text scoreText(font);
  scoreText.setCharacterSize(30);
  scoreText.setFillColor(sf::Color::White);
  scoreText.setPosition(sf::Vector2f(10.f, 10.f));

  /* BACKEND */
  unsigned int score{};
  sf::Vector2i direction(0, 1);  // initial snake direction
  sf::Vector2i nextDirection = direction;
  InputHandler inputHandler;
  bindSnakeControls(inputHandler, nextDirection, direction);
  Snake snake;
  sf::Vector2i startPos((WINDOW_SIZE_X / 2) / tileSize, (WINDOW_SIZE_Y / 2) / tileSize);
  for (int i = 0; i < 3; i++) {
    snake.append(startPos + sf::Vector2i(0, -1) * i);
  }

  sf::Vector2i foodPos = placeFood(cols, rows);
  sf::Clock clock;
  sf::Time moveInterval = sf::seconds(0.2f);
  sf::Time timeSinceLastMove = sf::Time::Zero;
  bool restart = false;

  /* GAME LOOP */
  while (window.isOpen()) {
    /* BACKEND */
    while (auto eventOpt = window.pollEvent()) {
      const sf::Event& event = *eventOpt;
      if (event.is<sf::Event::Closed>()) {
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
      direction = nextDirection;
      bool eat = (snake.getHead()->pos + direction == foodPos);
      bool collision = snake.move(direction, cols, rows, eat);
      if (collision) {
        restart = gameOver(window, score, font);
        if (restart) {
          // reset game state
          snake = Snake();
          for (int i = 0; i < 3; i++) {
            snake.append(startPos + sf::Vector2i(0, -1) * i);
          }
          direction = sf::Vector2i(0, 1);
          nextDirection = direction;
          foodPos = placeFood(cols, rows);
          score = 0;
        } else {
          window.close();
        }
      }
      if (eat) {
        score++;
        foodPos = placeFood(cols, rows);
      }
      timeSinceLastMove = sf::Time::Zero;  // reset timer
    }

    /* FRONTEND */
    window.clear();
    // draw score
    scoreText.setString("Score: " + std::to_string(score));
    window.draw(scoreText);
    // draw food
    sf::RectangleShape foodRect(sf::Vector2f(tileSize, tileSize));
    foodRect.setFillColor(sf::Color::Red);
    foodRect.setPosition(sf::Vector2f(foodPos.x * tileSize, foodPos.y * tileSize));
    window.draw(foodRect);
    // draw snake
    // printSnakePositions(snake);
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
