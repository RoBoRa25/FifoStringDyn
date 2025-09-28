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
 * @file FifoStringDyn.cpp
 * @brief Implementation of the FifoStringDyn class.
 */

#include "FifoStringDyn.h"

/**
 * @brief Destructor for FifoStringDyn.
 * Clears all elements and frees all allocated memory to prevent leaks.
 */
FifoStringDyn::~FifoStringDyn() {
    clear();
}

/**
 * @brief Pushes a new string onto the back of the queue.
 * @param s The string to be added.
 * @return `true` if the string was successfully added, `false` if memory allocation failed.
 */
bool FifoStringDyn::push(const String& s) {
    Node* n = new (std::nothrow) Node(s);
    if (!n) {
        return false;
    }
    if (_back) {
        _back->next = n;
    } else {
        _front = n;
    }
    _back = n;
    _count++;
    return true;
}

/**
 * @brief Overload for pushing a C-style string.
 * @param s A C-style string (`const char*`) to be added.
 * @return `true` if the string was successfully added, `false` otherwise.
 */
bool FifoStringDyn::push(const char* s) {
    return push(String(s));
}

/**
 * @brief Pops the string from the front of the queue.
 * @param out A reference to a `String` where the popped value will be stored.
 * @return `true` if a string was popped, `false` if the queue was empty.
 */
bool FifoStringDyn::pop(String& out) {
    if (!_front) {
        return false;
    }
    Node* n = _front;
    out = std::move(n->value); // Use move semantics for efficiency
    _front = n->next;
    if (!_front) {
        _back = nullptr;
    }
    delete n;
    _count--;
    return true;
}

/**
 * @brief Peeks at the string at the front of the queue without removing it.
 * @param out A reference to a `String` where the value will be stored.
 * @return `true` if a string was peeked, `false` if the queue was empty.
 */
bool FifoStringDyn::peek(String& out) const {
    if (!_front) {
        return false;
    }
    out = _front->value;
    return true;
}

/**
 * @brief Clears the entire queue, freeing all memory.
 */
void FifoStringDyn::clear() {
    while (_front) {
        Node* n = _front;
        _front = _front->next;
        delete n;
    }
    _back = nullptr;
    _count = 0;
}

/**
 * @brief Checks if the queue is empty.
 * @return `true` if the queue contains no elements, `false` otherwise.
 */
bool FifoStringDyn::isEmpty() const {
    return _count == 0;
}

/**
 * @brief Gets the number of elements in the queue.
 * @return The number of elements currently in the queue.
 */
size_t FifoStringDyn::size() const {
    return _count;
}