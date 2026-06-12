#pragma once
#include <vector>
#include <string>
#include "../model/Sample.h"

class SampleRepository {
public:
    explicit SampleRepository(const std::string& filePath);
    const std::vector<Sample>& getAll() const;

private:
    std::vector<Sample> m_samples;
    void load(const std::string& filePath);
};
