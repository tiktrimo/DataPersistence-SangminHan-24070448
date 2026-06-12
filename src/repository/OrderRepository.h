#pragma once
#include "IRepository.h"
#include "../model/Order.h"
#include <string>

class OrderRepository : public IRepository<Order> {
public:
    explicit OrderRepository(const std::string& filePath);

    void save(const Order& order)              override;
    void update(const Order& order)            override;
    void remove(const std::string& id)         override;
    std::optional<Order> findById(const std::string& id) const override;
    std::vector<Order>   findAll()             const override;
    bool exists(const std::string& id)         const override;
    std::vector<Order>   findByStatus(OrderStatus status) const;

private:
    std::string filePath_;

    std::vector<Order> loadAll()  const;
    void               saveAll(const std::vector<Order>& orders) const;
    static Order       parseLine(const std::string& line);
    static std::string toLine(const Order& o);
};
