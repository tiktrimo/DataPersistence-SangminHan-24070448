#pragma once
#include "IRepository.h"
#include "../model/Sample.h"
#include <string>

class SampleRepository : public IRepository<Sample> {
public:
    explicit SampleRepository(const std::string& filePath);

    void save(const Sample& sample)              override;
    void update(const Sample& sample)            override;
    void remove(const std::string& id)           override;
    std::optional<Sample> findById(const std::string& id) const override;
    std::vector<Sample>   findAll()              const override;
    bool exists(const std::string& id)           const override;

private:
    std::string filePath_;

    std::vector<Sample> loadAll()   const;
    void                saveAll(const std::vector<Sample>& samples) const;
    static Sample       parseLine(const std::string& line);
    static std::string  toLine(const Sample& s);
};
