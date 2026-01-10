#pragma once
#include <SFML/System/Vector2.hpp>
#include <functional>

class Node {
public:
  sf::Vector2i pos{};
  Node* next;
  Node* prev;
  Node(sf::Vector2i pos);
  ~Node() = default;
};

class Snake {
public:
  Snake();
  ~Snake();

  void prepend(const sf::Vector2i& pos);
  void append(const sf::Vector2i& pos);
  void deleteTail();

  void move(const sf::Vector2i& direction, const uint& cols, const uint& rows, bool eat = false);
  void moveRight(bool eat = false);
  void moveLeft(bool eat = false);
  void moveDown(bool eat = false);
  void moveUp(bool eat = false);

  Node* getHead();
  void traverse(const std::function<void(const sf::Vector2i&)>& func) const;

private:
  Node* head;
  Node* tail;
};
