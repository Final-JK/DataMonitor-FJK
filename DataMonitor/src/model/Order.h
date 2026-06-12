#pragma once
#include <string>

enum class OrderStatus {
    RESERVED,
    REJECTED,
    PRODUCING,
    CONFIRMED,
    RELEASE,
    UNKNOWN
};

OrderStatus parseOrderStatus(const std::string& s);
std::string orderStatusToString(OrderStatus status);

struct Order {
    std::string orderId;
    std::string sampleId;
    std::string customerName;
    int quantity;
    OrderStatus status;
};
