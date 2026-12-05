#ifndef HELPER_H
#define HELPER_H

class MathCalculateHelper
{
private:
    int maximum = 0, minimum = 0;
public:
    MathCalculateHelper() {}
    MathCalculateHelper(int max, int min) : maximum(max), minimum(min) {}
    double GetProbByPullCount(const int &counter, const double &baseProb);
};


#endif