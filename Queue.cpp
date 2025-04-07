// Omri Sabag
// Mail - gunrhxcd2001@gmail.com

#include "Queue.hpp"

#include <iostream>


Queue::Queue(int capacity) {
  this->capacity = capacity;
  data = new int[capacity];
  front = 0;
  tail = 0;
  size = 0;
}

Queue::~Queue() {
  delete[] data;
}

void Queue::enqueue(int value) {
  if (size == capacity) throw std::string( "Queue is full");
  data[tail] = value;
  tail = (tail + 1) % capacity;
  size++;
}

int Queue::dequeue() {
  if (isEmpty()) throw std::string( "Queue is empty");
  int val = data[front];
  front = (front + 1) % capacity;
  size--;
  return val;
}

bool Queue::isEmpty() {
  return size == 0;
}



