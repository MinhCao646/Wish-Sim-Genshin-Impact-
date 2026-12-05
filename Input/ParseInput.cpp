#include "ParseInput.h"

void ParseInput::GotInput(){
    if(_kbhit()){
        gotCharacter = static_cast<uint8_t>(_getch());
    }
}

bool ParseInput::isPressedByKey(uint8_t key){
    return static_cast<bool>(gotCharacter == key);
}