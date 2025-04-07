// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#include "Node.hpp"
#include <iostream>

Node::Node(int vertex, int weight, Node* next) {
  this->vertex = vertex;
  this->weight = weight;
  this->next = next;

}
int Node::getVertex() {
  return this->vertex;

}
int Node::getWeight() {
  return this->weight;
}
Node* Node::getNext() {
  return this->next;

}
void Node::setNext(Node* next) {
  this->next = next;
}
void Node::setVertex(int vertex) {
  this->vertex = vertex;
}
void Node::setWeight(int weight) {
  this->weight = weight;
}


