#include "MonitorController.h"

MonitorController::MonitorController(const std::vector<Sample>& samples,
                                     const std::vector<Order>& orders)
    : m_samples(samples), m_orders(orders) {}

std::map<OrderStatus, int> MonitorController::countByStatus() const {
    std::map<OrderStatus, int> counts;
    counts[OrderStatus::RESERVED]  = 0;
    counts[OrderStatus::CONFIRMED] = 0;
    counts[OrderStatus::PRODUCING] = 0;
    counts[OrderStatus::RELEASE]   = 0;

    for (const auto& o : m_orders) {
        if (o.status == OrderStatus::REJECTED || o.status == OrderStatus::UNKNOWN)
            continue;
        counts[o.status]++;
    }
    return counts;
}

int MonitorController::totalValidOrders() const {
    int total = 0;
    for (const auto& o : m_orders) {
        if (o.status != OrderStatus::REJECTED && o.status != OrderStatus::UNKNOWN)
            total++;
    }
    return total;
}

std::vector<StockInfo> MonitorController::buildStockInfos() const {
    std::vector<StockInfo> result;
    for (const auto& s : m_samples) {
        StockInfo info;
        info.sample        = s;
        info.validOrderQty = validOrderQtyFor(s.id);

        if (s.stock == 0) {
            info.label   = "[고갈]";
            info.percent = 0;
        } else if (info.validOrderQty == 0 || s.stock >= info.validOrderQty) {
            info.label   = "[여유]";
            info.percent = (info.validOrderQty == 0)
                           ? 100
                           : s.stock * 100 / (s.stock + info.validOrderQty);
        } else {
            info.label   = "[부족]";
            info.percent = s.stock * 100 / (s.stock + info.validOrderQty);
        }
        result.push_back(info);
    }
    return result;
}

int MonitorController::validOrderQtyFor(const std::string& sampleId) const {
    int qty = 0;
    for (const auto& o : m_orders) {
        if (o.sampleId != sampleId) continue;
        if (o.status == OrderStatus::RESERVED  ||
            o.status == OrderStatus::CONFIRMED ||
            o.status == OrderStatus::PRODUCING) {
            qty += o.quantity;
        }
    }
    return qty;
}
