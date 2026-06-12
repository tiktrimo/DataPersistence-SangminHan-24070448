#include "SampleRepository.h"
#include <fstream>
#include <sstream>
#include <algorithm>

// File format (pipe-delimited):
// id|name|avgProductionTimeMin|yield|stock

SampleRepository::SampleRepository(const std::string& filePath)
    : filePath_(filePath) {}

Sample SampleRepository::parseLine(const std::string& line) {
    std::istringstream ss(line);
    std::string token;
    Sample s;
    std::getline(ss, s.id,   '|');
    std::getline(ss, s.name, '|');
    std::getline(ss, token,  '|'); s.avgProductionTimeMin = std::stod(token);
    std::getline(ss, token,  '|'); s.yield = std::stod(token);
    std::getline(ss, token,  '|'); s.stock = std::stoi(token);
    return s;
}

std::string SampleRepository::toLine(const Sample& s) {
    return s.id + "|" + s.name + "|" +
           std::to_string(s.avgProductionTimeMin) + "|" +
           std::to_string(s.yield) + "|" +
           std::to_string(s.stock);
}

std::vector<Sample> SampleRepository::loadAll() const {
    std::vector<Sample> result;
    std::ifstream file(filePath_);
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) result.push_back(parseLine(line));
    }
    return result;
}

void SampleRepository::saveAll(const std::vector<Sample>& samples) const {
    std::ofstream file(filePath_);
    for (const auto& s : samples) file << toLine(s) << "\n";
}

void SampleRepository::save(const Sample& sample) {
    auto all = loadAll();
    all.push_back(sample);
    saveAll(all);
}

void SampleRepository::update(const Sample& sample) {
    auto all = loadAll();
    for (auto& s : all) {
        if (s.id == sample.id) { s = sample; break; }
    }
    saveAll(all);
}

void SampleRepository::remove(const std::string& id) {
    auto all = loadAll();
    all.erase(std::remove_if(all.begin(), all.end(),
        [&](const Sample& s) { return s.id == id; }), all.end());
    saveAll(all);
}

std::optional<Sample> SampleRepository::findById(const std::string& id) const {
    for (const auto& s : loadAll()) {
        if (s.id == id) return s;
    }
    return std::nullopt;
}

std::vector<Sample> SampleRepository::findAll() const {
    return loadAll();
}

bool SampleRepository::exists(const std::string& id) const {
    return findById(id).has_value();
}
