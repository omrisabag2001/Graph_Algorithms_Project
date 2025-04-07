// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#ifndef QUEUE_HPP
#define QUEUE_HPP

#pragma once


/**
 * @brief A simple circular queue implementation using a fixed-size array.
 *
 * Used for graph traversal algorithms like BFS.
 */
class Queue {
private:
    int *data; //< The array holding the queue elements.
    int front; //< The index of the front element.
    int tail; //< The index where the next element will be inserted.
    int size; //< Current number of elements in the queue.
    int capacity; //< Maximum number of elements the queue can hold.

public:
    /**
     * @brief Constructs a Queue with the given capacity.
     * @param capacity Maximum number of elements the queue can hold.
     */
    Queue(int capacity);

    /**
     * @brief Destructor that deallocates internal memory.
     */
    ~Queue();

    /**
     * @brief Adds an element to the end of the queue.
     * @param value The value to enqueue.
     * @throws std::string if the queue is full.
     */
    void enqueue(int value);

    /**
     * @brief Removes and returns the front element of the queue.
     * @return The dequeued value.
     * @throws std::string if the queue is empty.
     */
    int dequeue();

    /**
     * @brief Checks whether the queue is empty.
     * @return true if the queue is empty, false otherwise.
     */
    bool isEmpty();
};

#endif // QUEUE_HPP
