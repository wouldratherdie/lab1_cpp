#pragma once

#include "Figure.h"
#include "Symbol.h"

#include "ArrayList.h"

// Represents a radial expanding explosion.
class Explosion : public Figure
{
public:
    // Creates an explosion with the specified parameters.
    Explosion(int initialX, int initialY,
        int requestedRadius, int windowWidth, int windowHeight);

    // Increases the explosion radius by one.
    void advance();

    // Draws the explosion.
    bool draw() const override;

    // Erases the explosion.
    bool erase() const override;

    // Checks whether the explosion is finished.
    bool isFinished() const;

private:
    // Represents a single explosion particle.
    struct Particle
    {
        int xPosition;
        int yPosition;
        Symbol symbol;
    };

    // Generates particles for the current radius.
    void generateParticles();

    int centerX;
    int centerY;

    int currentRadius;
    int maxRadius;

    int consoleWidth;
    int consoleHeight;

    bool finished;

    // Stores the particles of the current explosion stage.
    ArrayList<Particle> particles;
};