#ifndef BUFFER_H
#define BUFFER_H

#include <cstdint>
#include <windows.h>
#include <memory>
#include <string>

struct FrameBuffer
{
    static constexpr uint16_t WIDTH = 42;
    static constexpr uint16_t HEIGHT = 10;
};

class FrameBuilder{
private:
    FrameBuffer data;
    std::unique_ptr<CHAR_INFO[]> buffer;

    uint32_t getIndex(const uint16_t &x, const uint16_t &y){
        return (y * data.WIDTH + x);
    }
public:
    FrameBuilder() : buffer(std::make_unique<CHAR_INFO[]>(data.WIDTH * data.HEIGHT)) {}

    CHAR_INFO *getBuffer(){
        return buffer.get();
    }

    void ToBuffer(const char &data, CHAR_INFO *buffer, const uint16_t &x, const uint16_t &y, WORD attributes){
        size_t index = getIndex(x, y);

        buffer[index].Char.AsciiChar = data;
        buffer[index].Attributes = attributes;
    }
};

#endif