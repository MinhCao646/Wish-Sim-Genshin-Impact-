#include "Loader.h"

DataLoader Loader::loadedData(const std::string &nameFile){
    std::string fileName = nameFile + ".json";
    std::ifstream file(fileName);
    if(!file.is_open()){
        json writeData;
        writeData["Pull"]["maximum"] = 90;
        writeData["Pull"]["minimum"] = 36;
        std::ofstream createFile(fileName);
        if(createFile.is_open()){
            createFile << writeData.dump(4);
            createFile.close();
        }
        return DataLoader();
    }

    json data;
    file >> data;
    int max = 0, min = 0;
    max = data["Pull"].value("maximum", 90);
    min = data["Pull"].value("minimum", 36);
    file.close();

    return {max, min};
}