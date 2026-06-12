#include <iostream>
#include <windows.h>
#include "src/repository/SampleRepository.h"
#include "src/repository/OrderRepository.h"

static void printSamples(const std::vector<Sample>& samples) {
    for (const auto& s : samples) {
        std::cout << "  [" << s.id << "] " << s.name
                  << " | 수율:" << s.yield
                  << " | 재고:" << s.stock << "ea\n";
    }
}

static void printOrders(const std::vector<Order>& orders) {
    for (const auto& o : orders) {
        std::cout << "  [" << o.orderId << "] " << o.customerName
                  << " | " << o.sampleId
                  << " | " << o.quantity << "ea"
                  << " | " << orderStatusToString(o.status) << "\n";
    }
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    SampleRepository sampleRepo("data/samples.dat");
    OrderRepository  orderRepo("data/orders.dat");

    std::cout << "=== DataPersistence POC ===\n\n";

    // CREATE
    std::cout << "[CREATE] 시료 등록\n";
    sampleRepo.save({"S-001", "실리콘 웨이퍼-8인치", 0.5, 0.92, 100});
    sampleRepo.save({"S-002", "GaN 에피택셜-4인치",  0.3, 0.78,  50});
    sampleRepo.save({"S-003", "SiC 파워기판-6인치",  0.8, 0.92,  30});

    orderRepo.save({"ORD-20260612-0001", "S-001", "삼성전자", 30, OrderStatus::RESERVED});
    orderRepo.save({"ORD-20260612-0002", "S-003", "LG이노텍", 200, OrderStatus::PRODUCING});

    // READ
    std::cout << "\n[READ] 전체 시료 목록\n";
    printSamples(sampleRepo.findAll());

    std::cout << "\n[READ] 전체 주문 목록\n";
    printOrders(orderRepo.findAll());

    // UPDATE
    std::cout << "\n[UPDATE] S-001 재고 변경 (100 -> 70)\n";
    auto sample = sampleRepo.findById("S-001");
    if (sample) {
        sample->stock = 70;
        sampleRepo.update(*sample);
        std::cout << "  업데이트 완료: " << sampleRepo.findById("S-001")->stock << "ea\n";
    }

    std::cout << "\n[UPDATE] 주문 상태 변경 (PRODUCING -> CONFIRMED)\n";
    auto order = orderRepo.findById("ORD-20260612-0002");
    if (order) {
        order->status = OrderStatus::CONFIRMED;
        orderRepo.update(*order);
        std::cout << "  업데이트 완료: "
                  << orderStatusToString(orderRepo.findById("ORD-20260612-0002")->status) << "\n";
    }

    // DELETE
    std::cout << "\n[DELETE] S-002 삭제\n";
    sampleRepo.remove("S-002");
    std::cout << "  삭제 후 시료 수: " << sampleRepo.findAll().size() << "종\n";

    // PERSIST CHECK
    std::cout << "\n[PERSIST] 재시작 시뮬레이션 - 파일에서 재로드\n";
    SampleRepository sampleRepo2("data/samples.dat");
    OrderRepository  orderRepo2("data/orders.dat");
    std::cout << "  로드된 시료:\n";
    printSamples(sampleRepo2.findAll());
    std::cout << "  로드된 주문:\n";
    printOrders(orderRepo2.findAll());

    return 0;
}
