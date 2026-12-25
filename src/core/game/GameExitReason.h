#ifndef GAME_EXIT_REASON_H_
#define GAME_EXIT_REASON_H_

enum class GameExitReason {
    Normal,
    QuitToMain,
    QuitGame,
    LoadRequested
};

#endif