#ifndef COMMAND_TYPE_H_
#define COMMAND_TYPE_H_

enum class CommandType {
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,
    EndTurn,
    CycleDisplay,
    Quit,
    UseAbility,
    SaveGame,
    LoadGame,
    Invalid
};

#endif