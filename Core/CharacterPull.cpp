#include "CharacterPull.h"
constexpr uint8_t addUpToOutput = 1;

void CharacterPull::probsReCalculated(){
    data.probs = baseProbs;

    if(data.isGuaranteed){
        for(size_t i = 0; i < baseProbs.size(); ++i)
            data.probs.at(i) = baseProbs.at(i) + guaranteeOffset.at(i);
    }

    const double fiveStarProbOffset = (helper.GetProbByPullCount((uint8_t)data.fiveStarCounter, data.probs.at(2))) - data.probs.at(2);
    const double lowerStarTotal = data.probs[0] + data.probs[1];

    data.probs[2] += fiveStarProbOffset;

    for(int i = 0; i < 2; ++i){
        data.probs[i] -= fiveStarProbOffset * (data.probs[i] / lowerStarTotal);
    }
}

void CharacterPull::updatePityComparison(const uint8_t &counter){
    if(leastPity == 0) leastPity = counter;

    if(counter > highestPity) highestPity = counter;
    else if(counter < leastPity)  leastPity = counter; 
}

void CharacterPull::updateCounters(const ItemRarity &rarity){
    switch (rarity)
    {
    case ItemRarity::FiveStar:
        data.fourStarCounter = 0;
        data.fiveStarCounter = 0;
        break;

    case ItemRarity::FourStar:
        data.fourStarCounter = 0;
        ++data.fiveStarCounter;
        break;

    case ItemRarity::ThreeStar:
        ++data.fourStarCounter;
        ++data.fiveStarCounter;
        break;

    default:
        break;
    }
}

ItemRarity CharacterPull::pulledRarity(const double &value){
    if(data.fiveStarCounter >= 89){
        return ItemRarity::FiveStar;
    }

    if(data.fourStarCounter >= 9){
        if(value < data.probs.at(2))
            return ItemRarity::FiveStar;

        return ItemRarity::FourStar;
    }
    
    double cumulative = 0.0;
    for (size_t i = 0; i < data.probs.size(); i++)
    {
        cumulative += data.probs[i];

        if(value < cumulative) return static_cast<ItemRarity>(i + 1);
    }
    
    return ItemRarity::None;
}

PulledItems CharacterPull::pulledTypeForEachRarity(const ItemRarity &rarity){
    if(rarity == ItemRarity::FiveStar){
        updatePityComparison(data.fiveStarCounter + 1);
        ++fiveStarItem;
        double chanceToWin50 = (data.isGuaranteed)? 1.0 : 0.5;
        if(GetRandomDoubleValue(0, 1.0) <= chanceToWin50){
            data.isGuaranteed = false;
            return {
                rarity,
                static_cast<ItemType>(2),
                static_cast<uint8_t>(data.fiveStarCounter + addUpToOutput),
                static_cast<LostFortune>(0)
            };
        }
        else{
            data.isGuaranteed = true;
            return {
                rarity,
                static_cast<ItemType>(2),
                static_cast<uint8_t>(data.fiveStarCounter + addUpToOutput),
                static_cast<LostFortune>(1)
            };
        }
    }
    if(rarity == ItemRarity::FourStar){
        double rollChance = GetRandomDoubleValue(0, 1.0);
        if(rollChance < 0.5){
            return {
                rarity,
                static_cast<ItemType>(1),
                static_cast<uint8_t>(data.fourStarCounter + addUpToOutput),
                static_cast<LostFortune>(0)
            };
        }
        else{
            return {
                rarity,
                static_cast<ItemType>(2),
                static_cast<uint8_t>(data.fourStarCounter + addUpToOutput),
                static_cast<LostFortune>(0)
            };
        }
    }

    if(rarity == ItemRarity::ThreeStar){
        return {
            rarity,
            static_cast<ItemType>(1),
            static_cast<uint8_t>(data.fourStarCounter + addUpToOutput),
            static_cast<LostFortune>(0)
        };
    }

    return {ItemRarity::None, ItemType::None, 0, LostFortune::No};
}

void CharacterPull::increGlobalCounter(){
    this->globalCounter+= 10;
}

void CharacterPull::Pull(){
    increGlobalCounter();
    for (size_t i = 0; i < data.items.size(); i++)
    {
        probsReCalculated();
        double rolledDice = GetRandomDoubleValue(0, 1.0);
        ItemRarity gotRarity = pulledRarity(rolledDice);
        data.items.at(i) = PulledItems::packData(pulledTypeForEachRarity(gotRarity));
        updateCounters(gotRarity);
    }
}

std::array<uint16_t, 10> CharacterPull::getPulledList(){
    return this->data.items;
}

uint32_t CharacterPull::getCounter(){
    return this->globalCounter;
}