#ifndef ITEM_H
#define ITEM_H

#include <cstdint>

constexpr uint8_t GENERAL_MASK = 0x3, TYPE_SHIFT = 8, RARITY_SHIFT = 10, LOST_SHIFT = 12;

#define RARITY_TYPE 0
#define ITEM_TYPE 1
#define INDEX_TYPE 2
#define LOST_TYPE 3

enum class ItemRarity : uint8_t{
    None = 0,
    ThreeStar,
    FourStar,
    FiveStar
};

enum class ItemType : uint8_t{
    None = 0,
    Weapon,
    Character
};

enum class LostFortune : bool {
    No = 0,
    Yes
};

struct PulledItems
{
    ItemRarity rarity = ItemRarity::None;
    ItemType type = ItemType::None;
    uint8_t pullIndex = 0;
    LostFortune lost = LostFortune::No;

    static uint16_t packData(const PulledItems &item){
        return (static_cast<uint16_t>(item.lost) << LOST_SHIFT) | (static_cast<uint16_t>(item.rarity) << RARITY_SHIFT) | (static_cast<uint16_t>(item.type) << TYPE_SHIFT) | item.pullIndex;
    }

    static PulledItems resolveData(const uint16_t &data){
        return {
            static_cast<ItemRarity>((data >> RARITY_SHIFT) & GENERAL_MASK),
            static_cast<ItemType>((data >> TYPE_SHIFT) & GENERAL_MASK),
            static_cast<uint8_t>(data & 0xff),
            static_cast<LostFortune>(data >> LOST_SHIFT)
        };
    }

    static uint16_t resolveDataWithType(const uint16_t &data, const uint16_t type){ //type: 0(item rarity), 1(item type), 2(item pull index), 3(lost fortune).
        switch(type){
            case 0:
                return (data >> RARITY_SHIFT) & GENERAL_MASK;
            case 1:
                return (data >> TYPE_SHIFT) & GENERAL_MASK;
            case 2:
                return (data & 0xff);
            case 3:
                return (data >> LOST_SHIFT);
        }
    }
};

#endif