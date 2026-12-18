#pragma once

#include "Figure.h"
#include "Symbol.h"

#include "LinkedList.h"

// Represents a vertical moving line.
class Line : public Figure
{
public:
    // Creates a line with the specified parameters.
    Line(int initialX, int requestedLength,
        int windowHeight, SymbolColor initialColor);

    // Performs one movement step.А
    void advance();

    // Draws the line.
    bool draw() const override;

    // Erases the line.
    bool erase() const override;

    // Checks whether the line is finished.
    bool isFinished() const;

    // Returns the horizontal position of the line head.
    int getHeadX() const;

    // Returns the vertical position of the line head.
    int getHeadY() const;

    // Reduces the line length by one symbol.
    void shrink();

private:
    // Generates a random printable character.
    static char generateRandomCharacter();

    // Returns the current tail position.
    int getTailY() const;

    int xPosition;
    int lineLength;
    int consoleHeight;
    int currentY;
    SymbolColor lineColor;
    bool finished;

    // Stores the symbols of the line.
    LinkedList<Symbol> symbols;
};