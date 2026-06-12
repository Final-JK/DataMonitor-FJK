#pragma once
#include <vector>
#include <string>
#include "../model/Order.h"

class OrderRepository {
public:
    explicit OrderRepository(const std::string& filePath);
    const std::vector<Order>& getAll() const;

private:
    std::vector<Order> m_orders;
    void load(const std::string& filePath);
};
