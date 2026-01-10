// #include <stdio.h>
// #include <SFML/System/Vector2.hpp>
#include "snake.hpp"
#include <SFML/System/Vector2.hpp>
#include <functional>

Node::Node(sf::Vector2i pos) : pos(pos), next(nullptr), prev(nullptr) {}

Snake::Snake() : head(nullptr), tail(nullptr) {}
Snake::~Snake() {
  Node* currentNode = head;
  while (currentNode != nullptr) {
    Node* nextNode = currentNode->next;
    delete currentNode;
    currentNode = nextNode;
  }
}

void Snake::prepend(const sf::Vector2i& pos) {
  Node* newNode = new Node(pos);
  if (head == nullptr) {
    head = newNode;
    tail = newNode;
    return;
  }
  newNode->next = head;
  head->prev = newNode;
  head = newNode;
}
void Snake::append(const sf::Vector2i& pos) {
  Node* newNode = new Node(pos);
  if (head == nullptr) {
    head = newNode;
    tail = newNode;
    return;
  }
  tail->next = newNode;
  newNode->prev = tail;
  tail = newNode;
}
void Snake::deleteTail() {
  if (tail == nullptr) return;
  if (tail == head) {
    delete tail;
    head = nullptr;
    tail = nullptr;
    return;
  }
  Node* prevNode = tail->prev;
  prevNode->next = nullptr;
  delete tail;
  tail = prevNode;
}

void Snake::move(const sf::Vector2i& direction, bool eat) {
  prepend(sf::Vector2i(head->pos + direction));
  if (!eat) deleteTail();
}
void Snake::moveRight(bool eat) {
  move(sf::Vector2i(1, 0));
};
void Snake::moveLeft(bool eat) {
  move(sf::Vector2i(-1, 0));
};
void Snake::moveDown(bool eat) {
  move(sf::Vector2i(0, 1));
};
void Snake::moveUp(bool eat) {
  move(sf::Vector2i(0, -1));
};

Node* Snake::getHead() {
  return head;
}

void Snake::traverse(const std::function<void(const sf::Vector2i&)>& func) const {
  Node* currentNode = head;
  while (currentNode != nullptr) {
    func(currentNode->pos);
    currentNode = currentNode->next;
  }
}
