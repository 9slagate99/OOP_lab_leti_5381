#ifndef STATUS_FACTORY_H_
#define STATUS_FACTORY_H_

#include <memory>
#include <string>
#include <vector>

class Status;

class StatusFactory {
public:
    StatusFactory() = default;
    std::unique_ptr<Status> Create(const std::string& id) const;
    std::unique_ptr<Status> CreateRandom() const;
    std::unique_ptr<Status> Load(const std::string& id,
                                 const std::vector<int>& params) const;
};

#endif