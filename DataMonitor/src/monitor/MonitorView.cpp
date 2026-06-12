#include "MonitorView.h"
#include <iomanip>
#include <iostream>
#include <string>

static const char* FILLED = "\xe2\x96\x88";  // U+2588 FULL BLOCK
static const char* EMPTY  = "\xe2\x96\x91";  // U+2591 LIGHT SHADE

void MonitorView::printOrderStatus(const std::map<OrderStatus, int>& counts, int total) const {
    std::cout << "\n상태별 주문 현황\n";
    auto print = [&](OrderStatus s, const std::string& label, const std::string& note) {
        auto it = counts.find(s);
        int cnt = (it != counts.end()) ? it->second : 0;
        std::cout << "  " << std::left << std::setw(12) << label
                  << std::right << std::setw(4) << cnt << "건";
        if (!note.empty()) std::cout << "  " << note;
        std::cout << "\n";
    };
    print(OrderStatus::RESERVED,  "RESERVED",  "");
    print(OrderStatus::CONFIRMED, "CONFIRMED", "");
    print(OrderStatus::PRODUCING, "PRODUCING", "<- 생산라인 대기");
    print(OrderStatus::RELEASE,   "RELEASE",   "");
    std::cout << "────────────────────\n";
    std::cout << "  " << std::left << std::setw(12) << "합계"
              << std::right << std::setw(4) << total << "건"
              << "  (REJECTED 제외)\n\n";
}

void MonitorView::printStockStatus(const std::vector<StockInfo>& infos) const {
    std::cout << "\n재고 현황\n";
    std::cout << std::left
              << std::setw(26) << "시료명"
              << std::setw(10) << "재고"
              << std::setw(8)  << "상태"
              << "잔여율\n";
    std::cout << std::string(60, '-') << "\n";

    for (const auto& info : infos) {
        std::string bar = makeBar(info.percent);
        std::cout << std::left  << std::setw(26) << info.sample.name
                  << std::right << std::setw(5)  << info.sample.stock << " ea"
                  << "  " << std::left << std::setw(8) << info.label
                  << bar << " " << std::right << std::setw(3) << info.percent << "%\n";
    }
    std::cout << "\n";
}

std::string MonitorView::makeBar(int percent, int width) const {
    int filled = width * percent / 100;
    std::string bar;
    for (int i = 0; i < filled; ++i)  bar += FILLED;
    for (int i = filled; i < width; ++i) bar += EMPTY;
    return bar;
}
