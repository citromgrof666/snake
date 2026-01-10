// #include <stdio.h>
// #include <SFML/System/Vector2.hpp>
// #include "snake.hpp"

class Node {
public:
  int x{};
  int y{};
  Node* next;
  Node* prev;
  Node(int x, int y) : x(x), y(y), next(nullptr), prev(nullptr) {}
  ~Node() = default;
};

class Snake {
public:
  Snake() : head(nullptr), tail(nullptr) {}
  ~Snake() {
    Node* currentNode = head;
    while (currentNode != nullptr) {
      Node* nextNode = currentNode->next;
      delete currentNode;
      currentNode = nextNode;
    }
  }
  void prepend(const int& x, const int& y) {
    Node* newNode = new Node(x, y);
    if (head == nullptr) {
      head = newNode;
      tail = newNode;
      return;
    }
    newNode->next = head;
    head->prev = newNode;
    head = newNode;
  }
  void append(const int& x, const int& y) {
    Node* newNode = new Node(x, y);
    if (head == nullptr) {
      head = newNode;
      tail = newNode;
      return;
    }
    tail->next = newNode;
    newNode->prev = tail;
    tail = newNode;
  }
  void deleteTail() {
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
  void moveRight(bool eat = false) {
    prepend(head->x + 1, head->y);
    if (!eat) {
      delete tail;
    }
  };
  void moveLeft(bool eat = false) {
    prepend(head->x - 1, head->y);
    if (!eat) {
      delete tail;
    }
  };
  void moveDown(bool eat = false) {
    prepend(head->x, head->y + 1);
    if (!eat) {
      delete tail;
    }
  };
  void moveUp(bool eat = false) {
    prepend(head->x, head->y - 1);
    if (!eat) {
      delete tail;
    }
  };

private:
  Node* head;
  Node* tail;
};

// Snake::Snake(Node*& head, Node*& tail, const int& x, const int& y) {}
