#ifndef INPUT_SYSTEM_H_
#define INPUT_SYSTEM_H_

#include <iosfwd>
#include <string>
#include "core/input/Command.h"
#include "core/input/InputConfig.h"
#include "core/input/ReadStatus.h"
#include "core/text/TextParser.h"

class InputSystem {
public:
    InputSystem(const InputConfig& config, std::istream& input);
    Command ReadCommand() const;
    ReadStatus ReadInt(int min_value, int max_value, int& value) const;
    ReadStatus ReadLine(std::string& line) const;
    ReadStatus ReadCoordinates(int& x, int& y) const;
    const InputConfig& GetConfig() const;

private:
    bool ReadRawLine(std::string& line) const;
    InputConfig config_;
    std::istream& input_;
    TextParser text_parser_;
};

#endif