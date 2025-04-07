// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#ifndef STACK_HPP
#define STACK_HPP

#pragma once


/**
 * @brief A simple stack implementation using a fixed-size array.
 *
 * Used in graph algorithms like DFS. Supports push, pop, and basic capacity checks.
 */
class Stack {
    int *data;  //< Array to store the stack elements.
    int size;    //< Current number of elements in the stack.
    int capacity;   //< Maximum number of elements the stack can hold.

public:
    /**
     * @brief Constructs a stack with the specified capacity.
     * @param capacity Maximum size of the stack.
     */
    Stack(int capacity);

    /**
     * @brief Destructor. Frees dynamically allocated memory.
     */
    ~Stack();

    /**
     * @brief Pushes a value onto the top of the stack.
     *
     * @param val The value to push.
     * @throws std::string if the stack is full.
     */
    void push(int val);

    /**
     * @brief Pops the top value from the stack.
     *
     * @return The popped value.
     * @throws std::string if the stack is empty.
     */
    int pop();

    /**
     * @brief Checks if the stack is empty.
     * @return true if empty, false otherwise.
     */
    bool isEmpty();

    /**
     * @brief Checks if the stack is full.
     * @return true if full, false otherwise.
     */
    bool isFull();
};


#endif //STACK_HPP
