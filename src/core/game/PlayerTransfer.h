#ifndef PLAYER_TRANSFER_H_
#define PLAYER_TRANSFER_H_

#include <memory>

class Robot;
class RobotManager;

class PlayerTransfer {
public:
    std::unique_ptr<Robot> Detach(RobotManager& manager, Robot* player,
                                  bool keep_statuses) const;
    Robot* Attach(RobotManager& manager, std::unique_ptr<Robot> player,
                  Robot* generated_player) const;
};

#endif