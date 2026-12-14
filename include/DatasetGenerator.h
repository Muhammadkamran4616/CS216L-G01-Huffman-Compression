#ifndef DATASETGENERATOR_H
#define DATASETGENERATOR_H

#include <string>

class DatasetGenerator {
public:
    static bool generateText(const std::string& path, int records);
    static bool generateLargeFile(const std::string& path, long long bytes);
};

#endif