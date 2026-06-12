#include "SampleRepository.h"
#include "../../include/nlohmann/json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

SampleRepository::SampleRepository(const std::string& filePath) {
    load(filePath);
}

const std::vector<Sample>& SampleRepository::getAll() const {
    return m_samples;
}

void SampleRepository::load(const std::string& filePath) {
    std::ifstream ifs(filePath);
    if (!ifs.is_open()) {
        std::cerr << "[경고] samples.json 파일을 열 수 없습니다: " << filePath << "\n";
        return;
    }
    try {
        json j;
        ifs >> j;
        for (const auto& item : j) {
            Sample s;
            s.id                 = item.at("id").get<std::string>();
            s.name               = item.at("name").get<std::string>();
            s.avgProductionTime  = item.at("avgProductionTime").get<double>();
            s.yield              = item.at("yield").get<double>();
            s.stock              = item.at("stock").get<int>();
            m_samples.push_back(std::move(s));
        }
    } catch (const json::exception& e) {
        std::cerr << "[오류] samples.json 파싱 실패: " << e.what() << "\n";
        m_samples.clear();
    }
}
