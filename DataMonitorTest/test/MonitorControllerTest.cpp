#include <gtest/gtest.h>
#include "../../DataMonitor/src/monitor/MonitorController.h"

static std::vector<Sample> makeSamples() {
    return {
        {"S-001", "웨이퍼A", 0.5, 0.9, 480},
        {"S-002", "웨이퍼B", 0.3, 0.8, 0},
        {"S-003", "웨이퍼C", 0.4, 0.7, 100},
    };
}

static std::vector<Order> makeOrders() {
    return {
        {"ORD-001", "S-001", "고객A", 150, OrderStatus::CONFIRMED},
        {"ORD-002", "S-001", "고객B", 100, OrderStatus::RELEASE},
        {"ORD-003", "S-001", "고객C",  50, OrderStatus::REJECTED},
        {"ORD-004", "S-002", "고객D", 300, OrderStatus::RESERVED},
        {"ORD-005", "S-003", "고객E",  80, OrderStatus::PRODUCING},
    };
}

TEST(MonitorControllerTest, CountByStatusExcludesRejected) {
    auto samples = makeSamples();
    auto orders  = makeOrders();
    MonitorController ctrl(samples, orders);

    auto counts = ctrl.countByStatus();
    EXPECT_EQ(counts[OrderStatus::CONFIRMED], 1);
    EXPECT_EQ(counts[OrderStatus::RELEASE],   1);
    EXPECT_EQ(counts[OrderStatus::RESERVED],  1);
    EXPECT_EQ(counts[OrderStatus::PRODUCING], 1);

    int total = ctrl.totalValidOrders();
    EXPECT_EQ(total, 4);  // REJECTED 1건 제외
}

TEST(MonitorControllerTest, StockInfoLabel) {
    auto samples = makeSamples();
    auto orders  = makeOrders();
    MonitorController ctrl(samples, orders);

    auto infos = ctrl.buildStockInfos();
    // S-001: stock=480, validQty=150(CONFIRMED) → 여유
    EXPECT_EQ(infos[0].label, "[여유]");
    // S-002: stock=0 → 고갈
    EXPECT_EQ(infos[1].label, "[고갈]");
    EXPECT_EQ(infos[1].percent, 0);
    // S-003: stock=100, validQty=80(PRODUCING) → 여유
    EXPECT_EQ(infos[2].label, "[여유]");
}

TEST(MonitorControllerTest, StockInfoLabelBujeok) {
    std::vector<Sample> samples = {{"S-X", "웨이퍼X", 0.5, 0.9, 30}};
    std::vector<Order>  orders  = {{"ORD-X", "S-X", "고객X", 200, OrderStatus::RESERVED}};
    MonitorController ctrl(samples, orders);

    auto infos = ctrl.buildStockInfos();
    EXPECT_EQ(infos[0].label, "[부족]");
}

TEST(MonitorControllerTest, EmptyData) {
    std::vector<Sample> samples;
    std::vector<Order>  orders;
    MonitorController ctrl(samples, orders);

    EXPECT_TRUE(ctrl.buildStockInfos().empty());
    EXPECT_EQ(ctrl.totalValidOrders(), 0);
}
