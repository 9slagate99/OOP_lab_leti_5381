#include "core/entities/statuses/StatusFactory.h"
#include <cstdlib>
#include "core/entities/statuses/Burning.h"
#include "core/entities/statuses/Overload.h"
#include "core/entities/statuses/Shield.h"
#include "core/entities/statuses/Slowdown.h"

std::unique_ptr<Status> StatusFactory::Create(const std::string& id) const {
    if (id == "slowdown") return std::make_unique<Slowdown>();
    if (id == "overload") {
        return std::make_unique<Overload>();
    }
    if (id == "burning") {
        return std::make_unique<Burning>(3);
    }
    if (id == "shield") return std::make_unique<Shield>(20);
    return nullptr;
}

std::unique_ptr<Status> StatusFactory::CreateRandom() const {
    const std::vector<std::string> ids = {"slowdown", "overload", "burning", "shield"};
    return Create(ids[std::rand() % ids.size()]);
}

std::unique_ptr<Status> StatusFactory::Load(const std::string& id,
                                            const std::vector<int>& params) const {
    std::unique_ptr<Status> status = Create(id);
    if (status == nullptr || !status->LoadFromParams(params)) {
        return nullptr;
    }
    return status;
}