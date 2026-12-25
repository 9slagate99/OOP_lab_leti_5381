#ifndef SAVE_LOAD_HANDLER_H_
#define SAVE_LOAD_HANDLER_H_

#include <string>
#include "core/save/SaveData.h"
#include "core/save/SaveSystem.h"

class InputSystem;
class Renderer;

class SaveLoadHandler {
public:
    SaveLoadHandler(InputSystem& input_system, Renderer& renderer,
                    const SaveSystem& save_system);
    std::string RequestSaveFilename() const;
    void Save(const SaveData& data, const std::string& filename) const;
    std::string RequestLoadFilename() const;

private:
    std::string PromptFilename() const;

    InputSystem& input_system_;
    Renderer& renderer_;
    const SaveSystem& save_system_;
};

#endif