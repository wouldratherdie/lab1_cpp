#include "Line.h"
#include "ConsoleUtils.h"

#include <random>
#include <stdexcept>
#include <string>
#include <cstddef>

// Initializes the line parameters.
Line::Line(int initialX, int requestedLength,
    int windowHeight, SymbolColor initialColor)
    : xPosition(initialX),
    lineLength(requestedLength),
    consoleHeight(windowHeight),
    currentY(-1),
    lineColor(initialColor),
    finished(false)
{
    if (initialX < 0 || requestedLength < 1 || windowHeight < 1)
        throw std::invalid_argument("Invalid line parameters");
}

char Line::generateRandomCharacter()
{
    static const std::string characters =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    static std::mt19937 generator(std::random_device{}());

    static std::uniform_int_distribution<std::size_t> distribution(
        0, characters.size() - 1
    );

    return characters[distribution(generator)];
}

void Line::advance()
{
    if (finished)
        return;

    ++currentY;

    // Adds a new symbol to the head of the line.
    symbols.emplace_back(generateRandomCharacter(), lineColor);

    // Removes the oldest symbol if the line is too long.
    if (symbols.size() > static_cast<std::size_t>(lineLength))
        symbols.pop_front();

    if (currentY >= consoleHeight + lineLength - 1)
        finished = true;
}

int Line::getTailY() const
{
    return currentY - static_cast<int>(symbols.size()) + 1;
}

bool Line::draw() const
{
    const int tailY = getTailY();

    for (std::size_t index = 0; index < symbols.size(); ++index)
    {
        int yPosition = tailY + static_cast<int>(index);

        if (yPosition >= 0 && yPosition < consoleHeight)
        {
            if (!ConsoleUtils::drawSymbol(
                xPosition, yPosition, symbols[index]))
                return false;
        }
    }

    return true;
}

bool Line::erase() const
{
    const int tailY = getTailY();

    for (std::size_t index = 0; index < symbols.size(); ++index)
    {
        int yPosition = tailY + static_cast<int>(index);

        if (yPosition >= 0 && yPosition < consoleHeight)
        {
            if (!ConsoleUtils::eraseCharacter(xPosition, yPosition))
                return false;
        }
    }

    return true;
}

bool Line::isFinished() const
{
    return finished;
}

int Line::getHeadX() const
{
    return xPosition;
}

int Line::getHeadY() const
{
    return currentY;
}

void Line::shrink()
{
    if (finished)
        return;

    --lineLength;

    // Removes symbols exceeding the new line length.
    while (symbols.size() >
        static_cast<std::size_t>(lineLength))
    {
        symbols.pop_front();
    }

    // Marks the line as finished if it is destroyed
    // or has completely left the console.
    if (lineLength == 0 ||
        currentY >= consoleHeight + lineLength - 1)
    {
        finished = true;
    }
}