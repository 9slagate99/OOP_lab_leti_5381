#ifndef CELL_H_
#define CELL_H_

#include <cstdlib>
#include <memory>
#include <vector>

#include "core/entities/statuses/Status.h"

class Cell {
public:
    Cell() : is_passable_(true), is_discovered_(false) {}
    explicit Cell(bool is_passable) : is_passable_(is_passable), is_discovered_(false) {}

    bool IsPassable() const { return is_passable_; }
    bool IsDiscovered() const { return is_discovered_; }
    void Discover() { is_discovered_ = true; }
    void SetDiscovered(bool discovered) { is_discovered_ = discovered; }
    void SetPassable(bool passable) { is_passable_ = passable; }

    void AddStatus(std::unique_ptr<Status> status) {
        if (status) statuses_.push_back(std::move(status));
    }

    std::unique_ptr<Status> RemoveRandomStatus() {
        if (statuses_.empty()) return nullptr;
        int index = std::rand() % statuses_.size();
        std::unique_ptr<Status> status = std::move(statuses_[index]);
        statuses_.erase(statuses_.begin() + index);
        return status;
    }

    bool HasStatuses() const { return !statuses_.empty(); }
    int GetStatusCount() const { return statuses_.size(); }
    const std::vector<std::unique_ptr<Status>>& GetStatuses() const { return statuses_; }
    void ClearStatuses() { statuses_.clear(); }

private:
    bool is_passable_;
    bool is_discovered_;
    std::vector<std::unique_ptr<Status>> statuses_;
};

#endif