/*
 * Copyright (c) 2025 Orazio Franco <robora2025@gmail.com>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
/**
 * @file FifoStringDyn.h
 * @brief A dynamic FIFO queue for String objects.
 *
 * This class implements a First-In, First-Out (FIFO) queue using a dynamically
 * allocated linked list. It is designed for environments with memory
 * constraints, such as Arduino, providing a flexible way to manage
 * a queue of `String` objects without a predefined size limit.
 *
 * It uses the `std::nothrow` allocation to handle memory allocation
 * failures gracefully, which is a good practice in embedded systems
 * where memory can be fragmented or scarce.
 */

#ifndef FifoStringDyn_h
#define FifoStringDyn_h

#include <Arduino.h>
#include <new> // for std::nothrow

/**
 * @class FifoStringDyn
 * @brief Implements a dynamic FIFO queue for `String` objects.
 *
 * This class provides basic queue operations: `push`, `pop`, `peek`, `clear`,
 * `isEmpty`, and `size`. The underlying data structure is a singly-linked list,
 * which allows the queue to grow and shrink dynamically based on memory availability.
 */
class FifoStringDyn {
  private:
    /**
     * @struct Node
     * @brief A node in the linked list.
     *
     * Each node holds a `String` value and a pointer to the next node in the sequence.
     */
    struct Node {
      String value; ///< The string value stored in the node.
      Node* next;   ///< Pointer to the next node in the list.
      
      /**
       * @brief Node constructor.
       * @param v The string value to initialize the node with.
       */
      explicit Node(const String& v) : value(v), next(nullptr) {}
    };

    Node* _front;    ///< Pointer to the front of the queue (the next element to be popped).
    Node* _back;     ///< Pointer to the back of the queue (the last element pushed).
    size_t _count;   ///< The current number of elements in the queue.

  public:
    /**
     * @brief Constructor for FifoStringDyn.
     * Initializes an empty queue.
     */
    FifoStringDyn() : _front(nullptr), _back(nullptr), _count(0) {}

    /**
     * @brief Destructor for FifoStringDyn.
     * Clears all elements and frees all allocated memory to prevent leaks.
     */
    ~FifoStringDyn();

    /**
     * @brief Pushes a new string onto the back of the queue.
     * @param s The string to be added.
     * @return `true` if the string was successfully added, `false` if memory allocation failed.
     */
    bool push(const String& s);

    /**
     * @brief Overload for pushing a C-style string.
     * @param s A C-style string (`const char*`) to be added.
     * @return `true` if the string was successfully added, `false` otherwise.
     */
    bool push(const char* s);

    /**
     * @brief Pops the string from the front of the queue.
     * @param out A reference to a `String` where the popped value will be stored.
     * @return `true` if a string was popped, `false` if the queue was empty.
     */
    bool pop(String& out);

    /**
     * @brief Peeks at the string at the front of the queue without removing it.
     * @param out A reference to a `String` where the value will be stored.
     * @return `true` if a string was peeked, `false` if the queue was empty.
     */
    bool peek(String& out) const;

    /**
     * @brief Clears the entire queue, freeing all memory.
     */
    void clear();

    /**
     * @brief Checks if the queue is empty.
     * @return `true` if the queue contains no elements, `false` otherwise.
     */
    bool isEmpty() const;
    
    /**
     * @brief Gets the number of elements in the queue.
     * @return The number of elements currently in the queue.
     */
    size_t size() const;
};

#endif