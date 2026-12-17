#pragma once

// Defines the common interface for drawable figures.
class Figure
{
public:
    // Draws the figure in the console.
    virtual bool draw() const = 0;

    // Erases the figure from the console.
    virtual bool erase() const = 0;

    // Ensures correct destruction of derived figures.
    virtual ~Figure() = default;
};