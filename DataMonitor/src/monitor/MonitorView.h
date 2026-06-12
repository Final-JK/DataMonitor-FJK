#pragma once
#include <map>
#include <vector>
#include "../model/Order.h"
#include "MonitorController.h"

class MonitorView {
public:
    void printOrderStatus(const std::map<OrderStatus, int>& counts, int total) const;
    void printStockStatus(const std::vector<StockInfo>& infos) const;

private:
    std::string makeBar(int percent, int width = 10) const;
};
