#ifndef RENDERER_H
#define RENDERER_H

#include "CentralManagerUI.h"
#include <iostream>
#include <vector>

class ConsoleRenderer
{
private:
    CentralManagerUI central;
public:
    ConsoleRenderer(/* args */);
    void OutputFrame(const CHAR_INFO *buffer, SHORT xOnScreen, SHORT yOnScreen){
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD bufferSize = {FrameBuffer::WIDTH, FrameBuffer::HEIGHT};
        COORD bufferCoord = {0, 0};

        SMALL_RECT writeRegion = {xOnScreen, yOnScreen, static_cast<SHORT>(xOnScreen + FrameBuffer::WIDTH - 1), static_cast<SHORT>(yOnScreen + FrameBuffer::HEIGHT - 1)};

        if(!WriteConsoleOutputW(hConsole, buffer, bufferSize, bufferCoord, &writeRegion)) throw std::runtime_error("Error: WriteConsoleOutputW failed.");
    }

    void OutputAnotherStuff(const std::string &text, SHORT posX, SHORT posY) {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		size_t textLength = text.size();
		const SHORT width = static_cast<SHORT>(textLength);
		if (text.empty()) return;
		std::vector<CHAR_INFO> buffer(textLength);

        for(size_t i = 0; i < text.length(); ++i){
            buffer[i].Char.AsciiChar = text.at(i);
            buffer[i].Attributes = FOREGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        }

        COORD bufferSize = {(SHORT)textLength, 1};
        COORD bufferCoord = {0, 0};

        SMALL_RECT writeRegion = {posX, posY, (SHORT)(posX + textLength - 1), (SHORT)(posY + textLength - 1)};

        if(!WriteConsoleOutputA(hConsole, buffer.data(), bufferSize, bufferCoord, &writeRegion)) throw std::runtime_error("Error: WriteConsoleOutputA failed.");
    }
};

ConsoleRenderer::ConsoleRenderer(/* args */)
{
}

#endif