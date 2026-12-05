#ifndef INPUT_H
#define INPUT_H

#include <conio.h>
#include <cstdint>

namespace InputKeys
{
    constexpr uint8_t KEY_A = 97;
    constexpr uint8_t KEY_SPACE = 32;
    constexpr uint8_t KEY_Q = 113;
} // namespace InputKeys


class ParseInput
{
private:
    uint8_t gotCharacter = 0;
public:
    ParseInput() {}
    void GotInput();
	void ResetInput() { gotCharacter = 0; }
    bool isPressedByKey(uint8_t key);
};

#endif