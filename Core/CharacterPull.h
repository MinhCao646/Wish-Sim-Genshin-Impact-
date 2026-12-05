#ifndef CHARACTER_PULL_H
#define CHARACTER_PULL_H

#include "PullSystem.h"
#include "PulledItems.h"

#include "../Utils/RandomGen.h"
#include "../Utils/MathCalculateHelper.h"
///                                                  for 3, for 4, for 5
constexpr std::array<double, 3u> baseProbs =        {0.943, 0.051, 0.006};
constexpr std::array<double, 3u> guaranteeOffset =  {-0.089, 0.079, 0.01};

class CharacterPull : public PullSystem
{
private:
    uint32_t globalCounter = 0, leastPity = 0, highestPity = 0, fiveStarItem = 0;
    MathCalculateHelper helper;

    void updatePityComparison(const uint8_t &counter);
    void updateCounters(const ItemRarity &rarity);
    void probsReCalculated();
    ItemRarity pulledRarity(const double &value);
    PulledItems pulledTypeForEachRarity(const ItemRarity &rarity);
    void increGlobalCounter();
    
public:
    using PullSystem::PullSystem;
    CharacterPull() : PullSystem(baseProbs) {}
    CharacterPull(int max, int min) : PullSystem(baseProbs), helper(max, min) {}
    void Pull() override;
    std::array<uint16_t, 10> getPulledList();
    uint32_t getCounter();

    uint32_t getLeastPity(){
        return this->leastPity;
    }
    uint32_t getHighestPity(){
        return this->highestPity;
    }

    uint32_t getFiveStarItem(){
        return this->fiveStarItem;
    }
};

#endif