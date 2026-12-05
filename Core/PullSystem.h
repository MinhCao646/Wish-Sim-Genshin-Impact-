#ifndef PULL_SYSTEM_H
#define PULL_SYSTEM_H

#include "PulledItems.h"

#include <array>

struct PullSystemData
{
    std::array<uint16_t, 10> items{0};
    std::array<double, 3> probs{0};
    uint8_t fiveStarCounter = 0, fourStarCounter = 0;
    bool isGuaranteed = false;
};


class PullSystem
{
protected:
    PullSystemData data;
private:
    //
public:
    explicit PullSystem(const std::array<double, 3> &array){
        this->data.probs = array;
    }

    virtual void Pull() = 0;
};


#endif