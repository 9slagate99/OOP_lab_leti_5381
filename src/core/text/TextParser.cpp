#include "core/text/TextParser.h"
#include <sstream>

TextParser::LineType TextParser::ParseKeyValue(const std::string& line, std::string& key,
                                               std::string& value) const {
    std::string trimmed = Trim(line);
    if (trimmed.empty() || trimmed[0] == '#') {
        return LineType::Empty;
    }
    std::size_t separator = trimmed.find('=');
    if (separator == std::string::npos) {
        return LineType::Invalid;
    }
    key = Trim(trimmed.substr(0, separator));
    value = Trim(trimmed.substr(separator + 1));
    return LineType::KeyValue;
}

std::vector<std::string> TextParser::Split(const std::string& text, char delimiter) const {
    std::vector<std::string> parts;
    std::stringstream stream(text);
    std::string part;
    while (std::getline(stream, part, delimiter)) parts.push_back(part);
    return parts;
}


std::string TextParser::Trim(const std::string& text) const {
    std::size_t begin = text.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos) return "";
    std::size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(begin, end - begin + 1);
}