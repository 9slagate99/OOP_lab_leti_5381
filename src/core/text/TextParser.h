#ifndef TEXT_PARSER_H_
#define TEXT_PARSER_H_

#include <string>
#include <vector>

class TextParser {
public:
    enum class LineType {
        Empty,
        KeyValue,
        Invalid
    };

    LineType ParseKeyValue(const std::string& line, std::string& key,
                           std::string& value) const;
    std::vector<std::string> Split(const std::string& text, char delimiter) const;
    std::string Trim(const std::string& text) const;
};

#endif