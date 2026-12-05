#ifndef FILE_H
#define FILE_H

#include "../include/nlohmann/json.hpp"
#include <fstream>
#include <filesystem>

using json = nlohmann::json;

struct DataLoader
{
    int max = 0, min = 0;

    DataLoader() {
        max = 90;
        min = 36;
    }

    DataLoader(int max, int min){
        this->max = max;
        this->min = min;
    }
};


class Loader
{
private:
    /* data */
public:
    Loader() {}

    DataLoader loadedData(const std::string &filePath);
};

#endif