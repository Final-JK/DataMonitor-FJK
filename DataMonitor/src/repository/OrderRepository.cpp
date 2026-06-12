#include "OrderRepository.h"
#include "../../include/nlohmann/json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

OrderRepository::OrderRepository(const std::string& filePath) {
    load(filePath);
}

const std::vector<Order>& OrderRepository::getAll() const {
    return m_orders;
}

void OrderRepository::load(const std::string& filePath) {
    std::ifstream ifs(filePath);
    if (!ifs.is_open()) {
        std::cerr << "[경고] orders.json 파일을 열 수 없습니다: " << filePath << "\n";
        return;
    }
    try {
        json j;
        ifs >> j;
        for (const auto& item : j) {
            Order o;
            o.orderId      = item.at("orderId").get<std::string>();
            o.sampleId     = item.at("sampleId").get<std::string>();
            o.customerName = item.at("customerName").get<std::string>();
            o.quantity     = item.at("quantity").get<int>();
            o.status       = parseOrderStatus(item.at("status").get<std::string>());
            m_orders.push_back(std::move(o));
        }
    } catch (const json::exception& e) {
        std::cerr << "[오류] orders.json 파싱 실패: " << e.what() << "\n";
        m_orders.clear();
    }
}
