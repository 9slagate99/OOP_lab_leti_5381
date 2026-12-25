#ifndef SAVE_SERIALIZER_H_
#define SAVE_SERIALIZER_H_

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>
#include "core/field/Field.h"
#include "core/save/SaveData.h"
#include "core/text/TextParser.h"

class SaveSerializer {
public:
    bool Write(std::ostream& os, const SaveData& data) const;
    bool Read(std::istream& is, SaveData& data, std::string& error_message) const;

private:
    static const int kMaxObjectCount = Field::kMaxSize * Field::kMaxSize;
    static const int kMaxEntriesPerObject = 16;
    static const std::size_t kRobotFixedFieldCount = 13;
    static const std::size_t kCellFixedFieldCount = 4;

    bool WriteHeader(std::ostream& os, const SaveData& data) const;
    bool WriteCells(std::ostream& os, const SaveData& data) const;
    bool WriteRobots(std::ostream& os, const SaveData& data) const;
    void WriteNamedParams(std::ostream& os, const std::vector<std::string>& ids,
                          const std::vector<std::vector<int>>& params) const;
    bool ParseHeader(std::istream& is, SaveData& data) const;
    bool ParseModifiers(std::istream& is, SaveData& data) const;
    bool ParseCells(std::istream& is, SaveData& data) const;
    bool ParseRobots(std::istream& is, SaveData& data) const;
    bool ParseNamedParams(const std::vector<std::string>& parts, std::size_t& index,
                          std::vector<std::string>& ids,
                          std::vector<std::vector<int>>& params) const;
    bool ReadField(std::istream& is, const std::string& expected_key,
                   std::string& value) const;
    bool ReadIntField(std::istream& is, const std::string& expected_key, int& value) const;

    TextParser text_parser_;
};

#endif