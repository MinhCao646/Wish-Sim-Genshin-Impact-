#include "RandomGen.h"

#include <random>

std::random_device rd;
std::mt19937 gen(rd());

double GetRandomDoubleValue(double min, double max){
    std::uniform_real_distribution<double> dist (min, max);
    return dist(gen);
}

int GetRanDomIntegerValue(int min, int max){
    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}