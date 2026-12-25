#include "core/game/SaveLoadHandler.h"
#include "core/input/InputSystem.h"
#include "renderer/Renderer.h"

SaveLoadHandler::SaveLoadHandler(InputSystem& input_system, Renderer& renderer,
                                 const SaveSystem& save_system)
    : input_system_(input_system), renderer_(renderer), save_system_(save_system) {}

std::string SaveLoadHandler::RequestSaveFilename() const {
    std::string filename = PromptFilename();
    if (filename.empty()) {
        renderer_.PrintMessage("Save cancelled.");
    }
    return filename;
}


void SaveLoadHandler::Save(const SaveData& data, const std::string& filename) const {
    if (save_system_.Save(data, filename)) {
        renderer_.PrintSaveSuccess(filename);
    } else {
        renderer_.PrintSaveFailure();
    }
}

std::string SaveLoadHandler::RequestLoadFilename() const {
    std::string filename = PromptFilename();
    if (filename.empty()) {
        renderer_.PrintMessage("Load cancelled.");
        return "";
    }
    SaveData data;
    std::string error;
    if (!save_system_.Load(data, filename, error)) {
        renderer_.PrintLoadFailure(error);
        return "";
    }
    return filename;
}

std::string SaveLoadHandler::PromptFilename() const {
    renderer_.PrintPrompt("Enter save filename: ");
    std::string filename;
    input_system_.ReadLine(filename);
    return filename;
}