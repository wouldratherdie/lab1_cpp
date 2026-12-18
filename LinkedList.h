#pragma once

#include "List.h"

#include <stdexcept>
#include <utility>

// Represents a doubly linked list.
template<typename T>
class LinkedList : public List<T>
{
private:
    // Stores an element and links to neighboring nodes.
    struct Node
    {
        T value;
        Node* previous;
        Node* next;
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    std::size_t elementCount = 0;

    // Finds a node by its index.
    Node* getNode(std::size_t index) const
    {
        if (index >= elementCount)
            throw std::out_of_range("Invalid list index");

        if (index < elementCount / 2)
        {
            Node* node = head;

            for (std::size_t position = 0; position < index; ++position)
                node = node->next;

            return node;
        }

        Node* node = tail;

        for (std::size_t position = elementCount - 1;
            position > index; --position)
        {
            node = node->previous;
        }

        return node;
    }

    // Unlinks and destroys a node, returning its successor.
    Node* removeNode(Node* node)
    {
        Node* next = node->next;

        if (node->previous != nullptr)
            node->previous->next = next;
        else
            head = next;

        if (next != nullptr)
            next->previous = node->previous;
        else
            tail = node->previous;

        delete node;
        --elementCount;

        return next;
    }

public:
    // Provides read-only traversal of the list.
    class ConstIterator
    {
    private:
        friend class LinkedList;

        Node* current;

        explicit ConstIterator(Node* node) : current(node) {}

    public:
        // Returns the current element.
        const T& operator*() const
        {
            return current->value;
        }

        // Advances to the next node.
        ConstIterator& operator++()
        {
            current = current->next;
            return *this;
        }

        // Compares iterator positions.
        bool operator!=(const ConstIterator& other) const
        {
            return current != other.current;
        }
    };

    // Creates an empty list.
    LinkedList() = default;

    // Prevents shallow copying of owned nodes.
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // Releases all nodes.
    ~LinkedList() override
    {
        clear();
    }

    // Adds an element to the end.
    void add(T value) override
    {
        insert(elementCount, std::move(value));
    }

    // Inserts an element before the specified position.
    void insert(std::size_t index, T value) override
    {
        if (index > elementCount)
            throw std::out_of_range("Invalid insertion index");

        Node* next = index == elementCount ? nullptr : getNode(index);
        Node* previous = next != nullptr ? next->previous : tail;

        Node* node = new Node{ std::move(value), previous, next };

        if (previous != nullptr)
            previous->next = node;
        else
            head = node;

        if (next != nullptr)
            next->previous = node;
        else
            tail = node;

        ++elementCount;
    }

    // Removes an element by index.
    void remove(std::size_t index) override
    {
        removeNode(getNode(index));
    }

    // Returns the current number of elements.
    std::size_t getSize() const override
    {
        return elementCount;
    }

    // Returns an element by index.
    T& get(std::size_t index)
    {
        return getNode(index)->value;
    }

    // Returns an element of a const list by index.
    const T& get(std::size_t index) const
    {
        return getNode(index)->value;
    }

    // Removes all elements.
    void clear()
    {
        while (head != nullptr)
            removeNode(head);
    }

    // Returns an iterator to the first element.
    ConstIterator begin() const
    {
        return ConstIterator(head);
    }

    // Returns an iterator past the last element.
    ConstIterator end() const
    {
        return ConstIterator(nullptr);
    }

    // Removes the element at a valid iterator of this list.
    ConstIterator erase(ConstIterator position)
    {
        if (position.current == nullptr)
            throw std::out_of_range("Invalid iterator");

        return ConstIterator(removeNode(position.current));
    }
};
