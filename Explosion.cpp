#include "Explosion.h"
#include "ConsoleUtils.h"

#include <array>
#include <random>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include <cstddef>

// Initializes the explosion parameters.
Explosion::Explosion(int initialX, int initialY,
    int requestedRadius, int windowWidth, int windowHeight)
    : centerX(initialX),
    centerY(initialY),
    currentRadius(1),
    maxRadius(requestedRadius),
    consoleWidth(windowWidth),
    consoleHeight(windowHeight),
    finished(false)
{
    if (initialX < 0 || initialX >= windowWidth ||
        initialY < 0 || requestedRadius < 1 ||
        requestedRadius > 10 ||
        windowWidth < 1 || windowHeight < 1)
    {
        throw std::invalid_argument("Invalid explosion parameters");
    }

    generateParticles();
}

void Explosion::generateParticles()
{
    particles.clear();

    // Stores available explosion characters.
    static const std::string characters =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    // Stores available explosion colors.
    static const std::array<SymbolColor, 7> colors =
    {
        SymbolColor::Green,
        SymbolColor::Blue,
        SymbolColor::Cyan,
        SymbolColor::Red,
        SymbolColor::Magenta,
        SymbolColor::Yellow,
        SymbolColor::White
    };

    static std::mt19937 generator(std::random_device{}());

    std::uniform_int_distribution<std::size_t>
        characterDistribution(0, characters.size() - 1);

    std::uniform_int_distribution<std::size_t>
        colorDistribution(0, colors.size() - 1);

    // Generates the explosion contour.
    for (int offsetX = -currentRadius;
        offsetX <= currentRadius; ++offsetX)
    {
        for (int offsetY = -currentRadius;
            offsetY <= currentRadius; ++offsetY)
        {
            // Checks whether the point belongs to the contour.
            if (std::abs(offsetX) + std::abs(offsetY)
                != currentRadius)
            {
                continue;
            }

            int xPosition = centerX + offsetX;
            int yPosition = centerY + offsetY;

            // Skips particles outside the console.
            if (xPosition < 0 || xPosition >= consoleWidth ||
                yPosition < 0 || yPosition >= consoleHeight)
            {
                continue;
            }

            char character =
                characters[characterDistribution(generator)];

            SymbolColor color =
                colors[colorDistribution(generator)];

            particles.push_back({
                xPosition,
                yPosition,
                Symbol(character, color)
                });
        }
    }
}

void Explosion::advance()
{
    if (finished)
        return;

    // Finishes the explosion after its final stage.
    if (currentRadius >= maxRadius)
    {
        finished = true;
        particles.clear();
        return;
    }

    ++currentRadius;

    generateParticles();
}

bool Explosion::draw() const
{
    for (const auto& particle : particles)
    {
        if (!ConsoleUtils::drawSymbol(
            particle.xPosition,
            particle.yPosition,
            particle.symbol))
        {
            return false;
        }
    }

    return true;
}

bool Explosion::erase() const
{
    for (const auto& particle : particles)
    {
        if (!ConsoleUtils::eraseCharacter(
            particle.xPosition,
            particle.yPosition))
        {
            return false;
        }
    }

    return true;
}

bool Explosion::isFinished() const
{
    return finished;
}