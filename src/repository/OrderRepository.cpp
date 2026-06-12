#include "OrderRepository.h"
#include <fstream>
#include <sstream>
#include <algorithm>

// File format (pipe-delimited):
// orderId|sampleId|customerName|quantity|status

OrderRepository::OrderRepository(const std::string& filePath)
    : filePath_(filePath) {}

Order OrderRepository::parseLine(const std::string& line) {
    std::istringstream ss(line);
    std::string token;
    Order o;
    std::getline(ss, o.orderId,      '|');
    std::getline(ss, o.sampleId,     '|');
    std::getline(ss, o.customerName, '|');
    std::getline(ss, token,          '|'); o.quantity = std::stoi(token);
    std::getline(ss, token,          '|'); o.status = stringToOrderStatus(token);
    return o;
}

std::string OrderRepository::toLine(const Order& o) {
    return o.orderId + "|" + o.sampleId + "|" + o.customerName + "|" +
           std::to_string(o.quantity) + "|" + orderStatusToString(o.status);
}

std::vector<Order> OrderRepository::loadAll() const {
    std::vector<Order> result;
    std::ifstream file(filePath_);
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) result.push_back(parseLine(line));
    }
    return result;
}

void OrderRepository::saveAll(const std::vector<Order>& orders) const {
    std::ofstream file(filePath_);
    for (const auto& o : orders) file << toLine(o) << "\n";
}

void OrderRepository::save(const Order& order) {
    auto all = loadAll();
    all.push_back(order);
    saveAll(all);
}

void OrderRepository::update(const Order& order) {
    auto all = loadAll();
    for (auto& o : all) {
        if (o.orderId == order.orderId) { o = order; break; }
    }
    saveAll(all);
}

void OrderRepository::remove(const std::string& id) {
    auto all = loadAll();
    all.erase(std::remove_if(all.begin(), all.end(),
        [&](const Order& o) { return o.orderId == id; }), all.end());
    saveAll(all);
}

std::optional<Order> OrderRepository::findById(const std::string& id) const {
    for (const auto& o : loadAll()) {
        if (o.orderId == id) return o;
    }
    return std::nullopt;
}

std::vector<Order> OrderRepository::findAll() const {
    return loadAll();
}

bool OrderRepository::exists(const std::string& id) const {
    return findById(id).has_value();
}

std::vector<Order> OrderRepository::findByStatus(OrderStatus status) const {
    std::vector<Order> result;
    for (const auto& o : loadAll()) {
        if (o.status == status) result.push_back(o);
    }
    return result;
}
