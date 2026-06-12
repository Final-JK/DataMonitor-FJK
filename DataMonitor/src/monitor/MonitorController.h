#pragma once
#include <map>
#include <string>
#include <vector>
#include "../model/Order.h"
#include "../model/Sample.h"

struct StockInfo {
    Sample sample;
    int validOrderQty;  // RESERVED+CONFIRMED+PRODUCING 합산
    int percent;        // stock / (stock + validOrderQty) * 100
    std::string label;  // [여유] / [부족] / [고갈]
};

class MonitorController {
public:
    MonitorController(const std::vector<Sample>& samples,
                      const std::vector<Order>& orders);

    std::map<OrderStatus, int> countByStatus() const;
    int totalValidOrders() const;
    std::vector<StockInfo> buildStockInfos() const;

private:
    const std::vector<Sample>& m_samples;
    const std::vector<Order>&  m_orders;

    int validOrderQtyFor(const std::string& sampleId) const;
};
