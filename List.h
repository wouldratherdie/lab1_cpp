#pragma once

#include <cstddef>

// Defines a common interface for list containers.
template<typename T>
class List
{
public:
    // Adds an element to the end of the list.
    virtual void add(T value) = 0;

    // Inserts an element at the specified position.
    virtual void insert(std::size_t index, T value) = 0;

    // Removes the element at the specified position.
    virtual void remove(std::size_t index) = 0;

    // Returns the current number of elements.
    virtual std::size_t getSize() const = 0;

    // Ensures correct destruction of derived containers.
    virtual ~List() = default;
};
