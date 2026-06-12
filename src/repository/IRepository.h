#pragma once
#include <vector>
#include <string>
#include <optional>

template<typename T>
class IRepository {
public:
    virtual ~IRepository() = default;

    virtual void        save(const T& entity)              = 0;
    virtual void        update(const T& entity)            = 0;
    virtual void        remove(const std::string& id)      = 0;
    virtual std::optional<T>     findById(const std::string& id) const = 0;
    virtual std::vector<T>       findAll()                 const = 0;
    virtual bool        exists(const std::string& id)      const = 0;
};
