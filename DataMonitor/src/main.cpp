#include <iostream>
#include <string>
#include <windows.h>
#include "repository/SampleRepository.h"
#include "repository/OrderRepository.h"
#include "monitor/MonitorController.h"
#include "monitor/MonitorView.h"

static const std::string SAMPLES_PATH = "../../data/samples.json";
static const std::string ORDERS_PATH  = "../../data/orders.json";

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    SampleRepository sampleRepo(SAMPLES_PATH);
    OrderRepository  orderRepo(ORDERS_PATH);

    MonitorController controller(sampleRepo.getAll(), orderRepo.getAll());
    MonitorView       view;

    while (true) {
        std::cout << "\n[4] 모니터링\n\n";
        std::cout << "[1] 주문량 확인    [2] 재고량 확인    [0] 종료\n";
        std::cout << "선택 > ";

        int choice = 0;
        std::cin >> choice;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            continue;
        }

        if (choice == 0) {
            std::cout << "종료합니다.\n";
            break;
        } else if (choice == 1) {
            auto counts = controller.countByStatus();
            int total   = controller.totalValidOrders();
            view.printOrderStatus(counts, total);
        } else if (choice == 2) {
            auto infos = controller.buildStockInfos();
            view.printStockStatus(infos);
        } else {
            std::cout << "잘못된 입력입니다.\n";
        }
    }
    return 0;
}
