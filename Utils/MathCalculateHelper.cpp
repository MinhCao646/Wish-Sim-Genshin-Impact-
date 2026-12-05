#include "MathCalculateHelper.h"
#include <cmath>

double MathCalculateHelper::GetProbByPullCount(const int &counter, const double &baseProb){
    double remainder = counter % (this->maximum + 1);
    double calculated = (1 - baseProb) / (double)this->maximum;

    double products = baseProb + calculated * remainder;
    double calculatedRatio = (double)this->maximum / (double)this->minimum;
    
    return std::pow(products, calculatedRatio);
}