#pragma once

#include "List.h"

#include <memory>
#include <stdexcept>
#include <utility>

// Represents a contiguous dynamic array.
template<typename T>
class ArrayList : public List<T>
{
private:
    // Manages raw memory for the elements.
    std::allocator<T> allocator;
    T* elements = nullptr;

    std::size_t elementCount = 0;
    std::size_t capacity = 0;

    // Doubles the capacity when the array is full.
    void grow()
    {
        const std::size_t maxCapacity =
            std::allocator_traits<std::allocator<T>>::max_size(allocator);

        if (capacity == maxCapacity)
            throw std::length_error("Array capacity limit reached");

        std::size_t newCapacity = 1;

        if (capacity != 0)
        {
            newCapacity = capacity > maxCapacity / 2
                ? maxCapacity : capacity * 2;
        }

        reserve(newCapacity);
    }

public:
    // Creates an empty array.
    ArrayList() = default;

    // Prevents shallow copying of owned memory.
    ArrayList(const ArrayList&) = delete;
    ArrayList& operator=(const ArrayList&) = delete;

    // Destroys the elements and releases allocated memory.
    ~ArrayList() override
    {
        clear();

        if (elements != nullptr)
            allocator.deallocate(elements, capacity);
    }

    // Reserves memory without changing the number of elements.
    void reserve(std::size_t newCapacity)
    {
        if (newCapacity <= capacity)
            return;

        T* newElements = allocator.allocate(newCapacity);
        std::size_t constructedCount = 0;

        try
        {
            for (; constructedCount < elementCount; ++constructedCount)
            {
                std::construct_at(newElements + constructedCount,
                    std::move_if_noexcept(elements[constructedCount]));
            }
        }
        catch (...)
        {
            while (constructedCount > 0)
            {
                --constructedCount;
                std::destroy_at(newElements + constructedCount);
            }

            allocator.deallocate(newElements, newCapacity);
            throw;
        }

        for (std::size_t index = 0; index < elementCount; ++index)
            std::destroy_at(elements + index);

        if (elements != nullptr)
            allocator.deallocate(elements, capacity);

        elements = newElements;
        capacity = newCapacity;
    }

    // Adds an element to the end.
    void add(T value) override
    {
        insert(elementCount, std::move(value));
    }

    // Inserts an element at the specified position.
    void insert(std::size_t index, T value) override
    {
        if (index > elementCount)
            throw std::out_of_range("Invalid insertion index");

        if (elementCount == capacity)
            grow();

        if (index == elementCount)
        {
            std::construct_at(elements + elementCount, std::move(value));
            ++elementCount;
            return;
        }

        // Creates a new last element and shifts other elements right.
        std::construct_at(elements + elementCount,
            std::move(elements[elementCount - 1]));

        ++elementCount;

        for (std::size_t position = elementCount - 2;
            position > index; --position)
        {
            elements[position] = std::move(elements[position - 1]);
        }

        elements[index] = std::move(value);
    }

    // Removes an element by index.
    void remove(std::size_t index) override
    {
        if (index >= elementCount)
            throw std::out_of_range("Invalid removal index");

        erase(elements + index, elements + index + 1);
    }

    // Removes a valid range of elements from this array.
    void erase(T* first, T* last)
    {
        if (first == last)
            return;

        const std::size_t index = static_cast<std::size_t>(first - elements);
        const std::size_t count = static_cast<std::size_t>(last - first);

        // Shifts remaining elements left.
        for (std::size_t position = index;
            position < elementCount - count; ++position)
        {
            elements[position] = std::move(elements[position + count]);
        }

        // Destroys the unused elements at the end.
        for (std::size_t removedCount = 0;
            removedCount < count; ++removedCount)
        {
            --elementCount;
            std::destroy_at(elements + elementCount);
        }
    }

    // Returns the current number of elements.
    std::size_t getSize() const override
    {
        return elementCount;
    }

    // Returns an element by index.
    T& operator[](std::size_t index)
    {
        if (index >= elementCount)
            throw std::out_of_range("Invalid array index");

        return elements[index];
    }

    // Returns an element of a const array by index.
    const T& operator[](std::size_t index) const
    {
        if (index >= elementCount)
            throw std::out_of_range("Invalid array index");

        return elements[index];
    }

    // Removes all elements while preserving allocated memory.
    void clear()
    {
        while (elementCount > 0)
        {
            --elementCount;
            std::destroy_at(elements + elementCount);
        }
    }

    // Replaces all elements with copies of the specified value.
    void assign(std::size_t count, T value)
    {
        clear();
        reserve(count);

        while (elementCount < count)
        {
            std::construct_at(elements + elementCount, value);
            ++elementCount;
        }
    }

    // Returns a pointer to the allocated array.
    T* data()
    {
        return elements;
    }

    const T* data() const
    {
        return elements;
    }

    // Returns an iterator to the first element.
    T* begin()
    {
        return elements;
    }

    const T* begin() const
    {
        return elements;
    }

    // Returns an iterator past the last element.
    T* end()
    {
        return elements != nullptr ? elements + elementCount : nullptr;
    }

    const T* end() const
    {
        return elements != nullptr ? elements + elementCount : nullptr;
    }
};
