#include "core/game/PlayerTransfer.h"
#include "core/entities/robot/Robot.h"
#include "core/entities/robot/robot_manager/RobotManager.h"

std::unique_ptr<Robot> PlayerTransfer::Detach(RobotManager& manager, Robot* player,
                                              bool keep_statuses) const {
    std::unique_ptr<Robot> detached = manager.ExtractRobot(player);
    if (detached) {
        detached->RestoreFullEnergy();
        if (!keep_statuses) detached->ClearStatuses();
    }
    return detached;
}


Robot* PlayerTransfer::Attach(RobotManager& manager, std::unique_ptr<Robot> player,
                              Robot* generated_player) const {
    player->SetPosition(generated_player->GetPosition());
    manager.ExtractRobot(generated_player);
    Robot* attached = player.get();
    manager.AddRobot(std::move(player));
    return attached;
}