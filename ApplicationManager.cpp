#include "ApplicationManager.h"
#include "Line.h"
#include "ConsoleUtils.h"

#include <array>
#include <chrono>
#include <conio.h>
#include <memory>
#include <random>
#include <thread>
#include <iostream>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <vector>
#include <cstddef>

namespace
{
    // Selects a color for the entire line.
    SymbolColor selectLineColor(
        bool epilepsyMode,
        std::mt19937& generator)
    {
        if (!epilepsyMode)
            return SymbolColor::Green;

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

        std::uniform_int_distribution<int> distribution(
            0, static_cast<int>(colors.size()) - 1
        );

        return colors[distribution(generator)];
    }
}

int ApplicationManager::run(int argumentCount, char* arguments[])
{
    Settings settings{};

    if (argumentCount == 1)
    {
        if (!readInteractiveSettings(settings))
            return 1;
    }
    else if (argumentCount == 2 &&
        (std::string(arguments[1]) == "--help" ||
            std::string(arguments[1]) == "/?"))
    {
        showHelp();
        return 0;
    }
    else
    {
        if (!parseCommandLine(argumentCount, arguments, settings))
        {
            std::cerr << "Invalid command line arguments.\n";
            showHelp();
            return 1;
        }
    }

    if (!runAnimation(settings))
    {
        std::cerr << "Unable to run console animation.\n";
        return 1;
    }

    return 0;
}

bool ApplicationManager::parseInteger(
    const std::string& text,
    int minimum,
    int maximum,
    int& result)
{
    std::istringstream stream(text);
    char extraCharacter;

    if (!(stream >> result) || (stream >> extraCharacter))
        return false;

    return result >= minimum && result <= maximum;
}

bool ApplicationManager::readInteractiveSettings(Settings& settings) const
{
    std::string input;

    while (true)
    {
        std::cout << "Enter line frequency (1-30): ";

        if (!std::getline(std::cin, input))
            return false;

        if (parseInteger(input, 1, 30, settings.frequency))
            break;

        std::cout << "Invalid frequency. Try again.\n";
    }

    while (true)
    {
        std::cout << "Enter speed (1-30): ";

        if (!std::getline(std::cin, input))
            return false;

        if (parseInteger(input, 1, 30, settings.speed))
            break;

        std::cout << "Invalid speed. Try again.\n";
    }

    while (true)
    {
        std::cout << "Enter line length (1-30): ";

        if (!std::getline(std::cin, input))
            return false;

        if (parseInteger(input, 1, 30, settings.lineLength))
            break;

        std::cout << "Invalid length. Try again.\n";
    }

    while (true)
    {
        std::cout << "Enable epilepsy mode (Y/N): ";

        if (!std::getline(std::cin, input))
            return false;

        if (input.size() == 1)
        {
            char answer = static_cast<char>(
                std::toupper(static_cast<unsigned char>(input[0]))
                );

            if (answer == 'Y' || answer == 'N')
            {
                settings.epilepsyMode = (answer == 'Y');
                break;
            }
        }

        std::cout << "Enter Y or N.\n";
    }

    // Reads and validates the explosion probability.
    while (true)
    {
        std::cout << "Enter explosion probability (1-1000): ";

        if (!std::getline(std::cin, input))
            return false;

        if (parseInteger(input, 1, 1000,
            settings.explosionProbability))
            break;

        std::cout << "Invalid probability. Try again.\n";
    }

    // Reads and validates the minimum explosion radius.
    while (true)
    {
        std::cout << "Enter minimum explosion radius (1-10): ";

        if (!std::getline(std::cin, input))
            return false;

        if (parseInteger(input, 1, 10, settings.minExplosionRadius))
            break;

        std::cout << "Invalid radius. Try again.\n";
    }

    // Reads and validates the maximum explosion radius.
    while (true)
    {
        std::cout << "Enter maximum explosion radius ("
            << settings.minExplosionRadius << "-10): ";

        if (!std::getline(std::cin, input))
            return false;

        if (parseInteger(input, settings.minExplosionRadius,
            10, settings.maxExplosionRadius))
            break;

        std::cout << "Invalid radius. Try again.\n";
    }

    return true;
}

bool ApplicationManager::parseCommandLine(
    int argumentCount,
    char* arguments[],
    Settings& settings) const
{
    if (argumentCount != 8)
        return false;

    if (!parseInteger(arguments[1], 1, 30, settings.frequency))
        return false;

    if (!parseInteger(arguments[2], 1, 30, settings.speed))
        return false;

    if (!parseInteger(arguments[3], 1, 30, settings.lineLength))
        return false;

    std::string answer = arguments[4];

    if (answer.size() != 1)
        return false;

    char mode = static_cast<char>(
        std::toupper(static_cast<unsigned char>(answer[0]))
        );

    if (mode != 'Y' && mode != 'N')
        return false;

    settings.epilepsyMode = (mode == 'Y');

    if (!parseInteger(arguments[5], 1, 1000,
        settings.explosionProbability))
        return false;

    if (!parseInteger(arguments[6], 1, 10,
        settings.minExplosionRadius))
        return false;

    if (!parseInteger(arguments[7], settings.minExplosionRadius,
        10, settings.maxExplosionRadius))
        return false;

    return true;
}

void ApplicationManager::showHelp()
{
    std::cout
        << "Matrix - Command Line Help\n\n"
        << "Usage:\n"
        << "  lab1_cpp.exe <frequency> <speed> <length> "
        << "<Y/N> <probability> <minRadius> <maxRadius>\n\n"
        << "Parameters:\n"
        << "  frequency   - Line frequency (1-30)\n"
        << "  speed       - Line speed (1-30)\n"
        << "  length      - Line length (1-30)\n"
        << "  Y/N         - Enable or disable epilepsy mode\n"
        << "  probability - Explosion probability (1-1000)\n"
        << "  minRadius   - Minimum explosion radius (1-10)\n"
        << "  maxRadius   - Maximum explosion radius (minRadius-10)\n\n"
        << "Examples:\n"
        << "  lab1_cpp.exe 3 23 8 Y 500 1 5\n"
        << "  lab1_cpp.exe 5 10 15 N 100 2 10\n\n"
        << "Help:\n"
        << "  lab1_cpp.exe --help\n"
        << "  lab1_cpp.exe /?\n";
}

bool ApplicationManager::runAnimation(const Settings& settings) const
{
    int windowWidth = 0;
    int windowHeight = 0;

    if (!ConsoleUtils::getWindowSize(windowWidth, windowHeight) ||
        windowWidth <= 0 || windowHeight <= 0)
        return false;

    std::cout << "\nPress any key to stop the animation...\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(900));

    if (!ConsoleUtils::clearScreen())
        return false;

    if (!ConsoleUtils::setCursorVisible(false))
        return false;

    std::mt19937 generator(std::random_device{}());

    std::uniform_int_distribution<int> xDistribution(
        0, windowWidth - 1
    );

    // Stores all currently active lines.
    std::vector<std::unique_ptr<Line>> lines;

    // Determines how often each line moves.
    const auto stepDuration =
        std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            std::chrono::duration<double>(1.0 / settings.speed)
        );

    using Clock = std::chrono::steady_clock;

    // Stores the scheduled appearance times for one second.
    std::vector<Clock::time_point> spawnTimes;

    // Generates random appearance moments from 0 to 1000 milliseconds.
    std::uniform_int_distribution<int> spawnDelayDistribution(0, 1000);

    auto scheduleStart = Clock::now();
    auto nextStep = scheduleStart;

    // Generates and sorts the appearance schedule for one second.
    auto generateSpawnSchedule = [&]()
        {
            spawnTimes.clear();

            for (int lineIndex = 0; lineIndex < settings.frequency; ++lineIndex)
            {
                const auto delay = std::chrono::milliseconds(
                    spawnDelayDistribution(generator)
                );

                spawnTimes.push_back(scheduleStart + delay);
            }

            std::sort(spawnTimes.begin(), spawnTimes.end());
        };

    // Generates the initial schedule.
    generateSpawnSchedule();

    std::size_t nextSpawnIndex = 0;

    // Indicates whether the animation is running without errors.
    bool animationSucceeded = true;

    while (!_kbhit())
    {
        const auto currentTime = Clock::now();

        // Processes all scheduled lines whose appearance time has arrived.
        while (true)
        {
            // Starts a new one-second scheduling period.
            if (nextSpawnIndex == spawnTimes.size())
            {
                scheduleStart += std::chrono::seconds(1);
                generateSpawnSchedule();
                nextSpawnIndex = 0;
            }

            // Waits until the next scheduled appearance moment.
            if (currentTime < spawnTimes[nextSpawnIndex])
                break;

            // Creates a new line.
            int xPosition = xDistribution(generator);

            SymbolColor color = selectLineColor(
                settings.epilepsyMode, generator
            );

            lines.push_back(std::make_unique<Line>(
                xPosition,
                settings.lineLength,
                windowHeight,
                color
            ));

            ++nextSpawnIndex;
        }

        // Advances and redraws all active lines.
        if (currentTime >= nextStep)
        {
            // Erases the previous positions of all lines.
            for (const auto& line : lines)
            {
                if (!line->erase())
                {
                    animationSucceeded = false;
                    break;
                }
            }

            if (!animationSucceeded)
                break;

            // Advances all active lines.
            for (const auto& line : lines)
            {
                line->advance();
            }

            // Removes lines that have completely left the screen.
            lines.erase(
                std::remove_if(
                    lines.begin(),
                    lines.end(),
                    [](const std::unique_ptr<Line>& line)
                    {
                        return line->isFinished();
                    }
                ),
                lines.end()
            );

            // Draws lines at their new positions.
            for (const auto& line : lines)
            {
                if (!line->draw())
                {
                    animationSucceeded = false;
                    break;
                }
            }

            if (!animationSucceeded)
                break;

            nextStep += stepDuration;
        }

        // Determines the next scheduled event.
        const auto nextSpawn = spawnTimes[nextSpawnIndex];
        const auto nextEvent = std::min(nextSpawn, nextStep);

        // Checks the keyboard at least every 10 milliseconds.
        const auto keyboardCheckTime =
            Clock::now() + std::chrono::milliseconds(10);

        std::this_thread::sleep_until(
            std::min(nextEvent, keyboardCheckTime)
        );
    }

    if (_kbhit())
        _getch();

    // Releases all remaining lines.
    lines.clear();

    ConsoleUtils::clearScreen();
    ConsoleUtils::setTextColor(SymbolColor::Green);
    ConsoleUtils::setCursorVisible(true);

    std::cout << "Animation stopped.\n";

    return animationSucceeded;
}