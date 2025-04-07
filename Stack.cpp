// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#include "Stack.hpp"
#include <iostream>


Stack::Stack(int capacity) {
    this->capacity = capacity;
    this->data = new int[capacity];
    this->size = 0;
}

int Stack::pop() {
    if (this->isEmpty()) {
        throw std::string("Stack is empty.");
    }
    this->size--;
    int res = this->data[this->size];
    return res;
}

void Stack::push(int val) {
    if (this->isFull()) {
        throw std::string("Stack is full.");
    }
    this->data[this->size] = val;
    this->size++;
}


bool Stack::isEmpty() {
    return this->size == 0;
}

bool Stack::isFull() {
    return this->size == this->capacity;
}

Stack::~Stack() {
    delete[] data;
}
