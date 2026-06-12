#include "MonitorView.h"
#include <iomanip>
#include <iostream>
#include <string>

static const char* FILLED = "\xe2\x96\x88";  // U+2588 FULL BLOCK
static const char* EMPTY  = "\xe2\x96\x91";  // U+2591 LIGHT SHADE

// UTF-8 문자열의 화면 표시 폭을 반환한다.
// 한글·CJK 등 전각 문자는 2칸, 그 외는 1칸으로 계산한다.
// std::setw는 바이트 수 기준이라 한글이 섞이면 정렬이 틀어지므로 이 함수로 대체한다.
static int displayWidth(const std::string& s) {
    int width = 0;
    for (size_t i = 0; i < s.size(); ) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        int cp = 0, bytes = 1;
        if      (c < 0x80) { cp = c;        bytes = 1; }
        else if (c < 0xE0) { cp = c & 0x1F; bytes = 2; }
        else if (c < 0xF0) { cp = c & 0x0F; bytes = 3; }
        else               { cp = c & 0x07; bytes = 4; }
        for (int j = 1; j < bytes && (i + j) < s.size(); ++j)
            cp = (cp << 6) | (static_cast<unsigned char>(s[i + j]) & 0x3F);
        i += bytes;
        if ((cp >= 0x1100 && cp <= 0x11FF) ||   // 한글 자모
            (cp >= 0x2E80 && cp <= 0x9FFF) ||   // CJK 및 관련 블록
            (cp >= 0xA960 && cp <= 0xA97F) ||   // 한글 자모 확장-A
            (cp >= 0xAC00 && cp <= 0xD7AF) ||   // 한글 음절
            (cp >= 0xF900 && cp <= 0xFAFF) ||   // CJK 호환 한자
            (cp >= 0xFF01 && cp <= 0xFF60))      // 전각 ASCII
            width += 2;
        else
            width += 1;
    }
    return width;
}

// 화면 표시 폭 기준으로 targetWidth 에 맞게 오른쪽에 공백을 채운다.
static std::string padRight(const std::string& s, int targetWidth) {
    int pad = targetWidth - displayWidth(s);
    return pad > 0 ? s + std::string(pad, ' ') : s;
}

// 화면 표시 폭 기준으로 targetWidth 에 맞게 왼쪽에 공백을 채운다.
static std::string padLeft(const std::string& s, int targetWidth) {
    int pad = targetWidth - displayWidth(s);
    return pad > 0 ? std::string(pad, ' ') + s : s;
}

void MonitorView::printOrderStatus(const std::map<OrderStatus, int>& counts, int total) const {
    std::cout << "\n상태별 주문 현황\n";
    auto print = [&](OrderStatus s, const std::string& label, const std::string& note) {
        auto it = counts.find(s);
        int cnt = (it != counts.end()) ? it->second : 0;
        // 레이블은 모두 ASCII 이므로 setw 사용 가능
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
    // "합계"는 한글이므로 padRight 로 폭 보정
    std::cout << "  " << padRight("합계", 12)
              << std::right << std::setw(4) << total << "건"
              << "  (REJECTED 제외)\n\n";
}

void MonitorView::printStockStatus(const std::vector<StockInfo>& infos) const {
    // 열 표시 폭 (화면 기준)
    constexpr int COL_NAME   = 24;  // 시료명
    constexpr int COL_STOCK  = 10;  // 재고 (오른쪽 정렬)
    constexpr int COL_STATUS =  9;  // 상태 레이블

    std::cout << "\n재고 현황\n";
    std::cout << padRight("시료명", COL_NAME)
              << padRight("재고", COL_STOCK)
              << padRight("상태", COL_STATUS)
              << "잔여율\n";
    std::cout << std::string(58, '-') << "\n";

    for (const auto& info : infos) {
        std::string stockStr = std::to_string(info.sample.stock) + " ea";
        std::string bar      = makeBar(info.percent);

        std::cout << padRight(info.sample.name, COL_NAME)
                  << padLeft(stockStr, COL_STOCK)
                  << "  " << padRight(info.label, COL_STATUS)
                  << bar
                  << std::right << std::setw(4) << info.percent << "%\n";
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
