#include "ConsoleUtils.h"
#include "ArrayList.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <Windows.h>
#include <climits>
#include <cstddef>
#include <algorithm>

namespace
{
    // Stores the prepared console frame.
    ArrayList<CHAR_INFO> frameBuffer;

    // Stores the frame dimensions.
    int frameWidth = 0;
    int frameHeight = 0;

    // Indicates whether a frame is being prepared.
    bool frameActive = false;

    // Converts a symbol color to a WinAPI console color.
    WORD getConsoleColor(SymbolColor color)
    {
        switch (color)
        {
        case SymbolColor::Green:
            return FOREGROUND_GREEN | FOREGROUND_INTENSITY;

        case SymbolColor::Blue:
            return FOREGROUND_BLUE | FOREGROUND_INTENSITY;

        case SymbolColor::Cyan:
            return FOREGROUND_GREEN | FOREGROUND_BLUE |
                FOREGROUND_INTENSITY;

        case SymbolColor::Red:
            return FOREGROUND_RED | FOREGROUND_INTENSITY;

        case SymbolColor::Magenta:
            return FOREGROUND_RED | FOREGROUND_BLUE |
                FOREGROUND_INTENSITY;

        case SymbolColor::Yellow:
            return FOREGROUND_RED | FOREGROUND_GREEN |
                FOREGROUND_INTENSITY;

        case SymbolColor::White:
        default:
            return FOREGROUND_RED | FOREGROUND_GREEN |
                FOREGROUND_BLUE;
        }
    }

    // Writes a character to the frame or directly to the console.
    bool writeCell(int x, int y, char value, WORD attributes)
    {
        if (x < 0 || y < 0)
            return false;

        CHAR_INFO cell{};

        cell.Char.AsciiChar = value;
        cell.Attributes = attributes;

        // Writes the character to the prepared frame.
        if (frameActive)
        {
            if (x >= frameWidth || y >= frameHeight)
                return false;

            std::size_t index =
                static_cast<std::size_t>(y) * frameWidth + x;

            frameBuffer[index] = cell;

            return true;
        }

        // Writes directly to the console if no frame is active.
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

        CONSOLE_SCREEN_BUFFER_INFO info{};

        if (console == nullptr || console == INVALID_HANDLE_VALUE ||
            !GetConsoleScreenBufferInfo(console, &info))
        {
            return false;
        }

        int width = info.srWindow.Right - info.srWindow.Left + 1;
        int height = info.srWindow.Bottom - info.srWindow.Top + 1;

        if (x >= width || y >= height)
            return false;

        SHORT consoleX =
            static_cast<SHORT>(info.srWindow.Left + x);

        SHORT consoleY =
            static_cast<SHORT>(info.srWindow.Top + y);

        COORD bufferSize = { 1, 1 };
        COORD bufferPosition = { 0, 0 };

        SMALL_RECT region =
        {
            consoleX, consoleY, consoleX, consoleY
        };

        return WriteConsoleOutputA(
            console,
            &cell,
            bufferSize,
            bufferPosition,
            &region
        ) != 0;
    }
}

bool ConsoleUtils::setCursorPosition(int x, int y)
{
    if (x < 0 || y < 0 || x > SHRT_MAX || y > SHRT_MAX)
        return false;

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    if (console == nullptr || console == INVALID_HANDLE_VALUE)
        return false;

    COORD position =
    {
        static_cast<SHORT>(x),
        static_cast<SHORT>(y)
    };

    return SetConsoleCursorPosition(console, position) != 0;
}

bool ConsoleUtils::setTextColor(SymbolColor color)
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    if (console == nullptr || console == INVALID_HANDLE_VALUE)
        return false;

    return SetConsoleTextAttribute(
        console, getConsoleColor(color)
    ) != 0;
}

bool ConsoleUtils::clearScreen()
{
    frameActive = false;

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFO info{};

    if (console == nullptr || console == INVALID_HANDLE_VALUE ||
        !GetConsoleScreenBufferInfo(console, &info))
    {
        return false;
    }

    DWORD cellCount = info.dwSize.X * info.dwSize.Y;
    DWORD written = 0;

    COORD home = { 0, 0 };

    if (!FillConsoleOutputCharacterA(
        console, ' ', cellCount, home, &written))
        return false;

    if (!FillConsoleOutputAttribute(
        console, info.wAttributes, cellCount, home, &written))
        return false;

    return SetConsoleCursorPosition(console, home) != 0;
}

bool ConsoleUtils::setCursorVisible(bool visible)
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo{};

    if (console == nullptr || console == INVALID_HANDLE_VALUE ||
        !GetConsoleCursorInfo(console, &cursorInfo))
    {
        return false;
    }

    cursorInfo.bVisible = visible;

    return SetConsoleCursorInfo(console, &cursorInfo) != 0;
}

bool ConsoleUtils::getWindowSize(int& width, int& height)
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFO info{};

    if (console == nullptr || console == INVALID_HANDLE_VALUE ||
        !GetConsoleScreenBufferInfo(console, &info))
    {
        return false;
    }

    width = info.srWindow.Right - info.srWindow.Left + 1;
    height = info.srWindow.Bottom - info.srWindow.Top + 1;

    return true;
}

bool ConsoleUtils::beginFrame(int width, int height)
{
    if (width < 1 || height < 1 ||
        width > SHRT_MAX || height > SHRT_MAX)
    {
        return false;
    }

    frameWidth = width;
    frameHeight = height;

    // Initializes an empty console cell.
    CHAR_INFO blank{};

    blank.Char.AsciiChar = ' ';
    blank.Attributes = getConsoleColor(SymbolColor::Green);

    // Fills the frame with empty cells.
    frameBuffer.assign(
        static_cast<std::size_t>(width) *
        static_cast<std::size_t>(height),
        blank
    );

    frameActive = true;

    return true;
}

bool ConsoleUtils::presentFrame()
{
    if (!frameActive)
        return false;

    frameActive = false;

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFO info{};

    if (console == nullptr || console == INVALID_HANDLE_VALUE ||
        !GetConsoleScreenBufferInfo(console, &info))
    {
        return false;
    }

    // Determines the visible console dimensions.
    int windowWidth =
        info.srWindow.Right - info.srWindow.Left + 1;

    int windowHeight =
        info.srWindow.Bottom - info.srWindow.Top + 1;

    int outputWidth = std::min(frameWidth, windowWidth);
    int outputHeight = std::min(frameHeight, windowHeight);

    if (outputWidth <= 0 || outputHeight <= 0)
        return false;

    COORD bufferSize =
    {
        static_cast<SHORT>(frameWidth),
        static_cast<SHORT>(frameHeight)
    };

    COORD bufferPosition = { 0, 0 };

    // Defines the visible output region.
    SMALL_RECT outputRegion =
    {
        info.srWindow.Left,
        info.srWindow.Top,
        static_cast<SHORT>(info.srWindow.Left + outputWidth - 1),
        static_cast<SHORT>(info.srWindow.Top + outputHeight - 1)
    };

    // Displays the completed frame.
    return WriteConsoleOutputA(
        console,
        frameBuffer.data(),
        bufferSize,
        bufferPosition,
        &outputRegion
    ) != 0;
}

bool ConsoleUtils::drawSymbol(int x, int y, const Symbol& symbol)
{
    return writeCell(
        x,
        y,
        symbol.getValue(),
        getConsoleColor(symbol.getColor())
    );
}

bool ConsoleUtils::eraseCharacter(int x, int y)
{
    return writeCell(
        x,
        y,
        ' ',
        getConsoleColor(SymbolColor::Green)
    );
}
