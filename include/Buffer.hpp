#pragma once

#include <string>
#include <vector>

namespace kikoo {

class Buffer {
public:
    Buffer() = default;

    bool loadFromFile(const std::string& path);
    bool saveToFile() const;

    void insertChar(char c);
    void insertNewline();
    void deleteChar();
    void deleteForward();

    void moveCursor(int key, int screen_rows, int screen_cols);
    void scroll(int screen_rows, int screen_cols);

    const std::vector<std::string>& lines() const { return lines_; }
    int cx() const { return cx_; }
    int cy() const { return cy_; }
    int rowOffset() const { return row_offset_; }
    int colOffset() const { return col_offset_; }
    const std::string& filename() const { return filename_; }
    void setFilename(const std::string& name) { filename_ = name; }
    bool isDirty() const { return dirty_; }
    const std::string& statusMessage() const { return status_msg_; }
    void setStatusMessage(const std::string& msg) { status_msg_ = msg; }

private:
    std::vector<std::string> lines_{""};
    int cx_{0};
    int cy_{0};
    int row_offset_{0};
    int col_offset_{0};
    std::string filename_{"[No Name]"};
    bool dirty_{false};
    std::string status_msg_{"CTRL+S: Save | CTRL+Q: Quit"};
};

} // namespace kikoo