#ifndef MANAGER_H
#define MANAGER_H

#include <string>
#include <cstdint>
#include <vector>

#include "../Core/CharacterPull.h"
#include "FrameBuffer.h"

constexpr std::array<WORD, 4> rarityColors = {(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED), 
                                              (FOREGROUND_BLUE | FOREGROUND_GREEN), 
                                              (FOREGROUND_BLUE | FOREGROUND_RED), 
                                              (FOREGROUND_GREEN | FOREGROUND_RED)};

class CentralManagerUI
{
private:
    std::vector<std::string> TypeTextOutput     = {"None", "Weapon", "Character"};
    std::vector<std::string> LostTextOutput     = {"No", "Yes"};

    std::string mainText = "Item: ", typeText = " Type: ";

    uint16_t startingX = 0, startingY = 0, boxGap = 10;

    FrameBuilder builder;

    WORD GetRarityColor(ItemRarity &rarity)
    {
        return rarityColors[static_cast<size_t>(rarity)];
    }

public:
    CentralManagerUI() {}

    std::string PadString(const std::string &input, size_t width){
        if(input.length() >= width) return input.substr(0, width);
        return input + std::string(width - input.length(), ' ');
    }

    void EmplaceStringToBuffer(const std::array<uint16_t, 10> pulledItems, CHAR_INFO *buffer){
        for(size_t i = 0; i < FrameBuffer::HEIGHT; ++i){
            PulledItems item = PulledItems::resolveData(pulledItems.at(i));
            std::string parsed = mainText + typeText + PadString(TypeTextOutput[static_cast<size_t>(item.type)], 9) + "     " + 
                                 PadString(std::to_string(item.pullIndex), 2) + 
                                 " Lost: " + 
                                 PadString(LostTextOutput[static_cast<size_t>(item.lost)], 3); // total size is 39
            
            parsed = PadString(parsed, FrameBuffer::WIDTH);
            for(size_t j = 0; j < FrameBuffer::WIDTH; ++j){
                builder.ToBuffer(parsed.at(j), buffer, j, i, GetRarityColor(item.rarity));
            }
        }
    }
};


#endif