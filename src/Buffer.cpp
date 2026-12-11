#include "Buffer.hpp"
#include "Input.hpp"

#include <algorithm>
#include <fstream>

namespace kikoo {

bool Buffer::loadFromFile(const std::string& path) {
    filename_ = path;
    std::ifstream in(path);
    if (!in.is_open()) {
        lines_ = {""};
        dirty_ = false;
        status_msg_ = "New file: " + path;
        return false;
    }

    lines_.clear();
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines_.push_back(std::move(line));
    }

    if (lines_.empty()) {
        lines_.push_back("");
    }
    cx_ = 0;
    cy_ = 0;
    row_offset_ = 0;
    col_offset_ = 0;
    dirty_ = false;
    status_msg_ = "Loaded " + path;
    return true;
}

bool Buffer::saveToFile() const {
    if (filename_ == "[No Name]" || filename_.empty()) {
        return false;
    }

    std::ofstream out(filename_, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    for (std::size_t i = 0; i < lines_.size(); ++i) {
        out << lines_[i];
        if (i + 1 < lines_.size()) {
            out << '\n';
        }
    }
    return out.good();
}

void Buffer::insertChar(char c) {
    if (cy_ >= static_cast<int>(lines_.size())) {
        lines_.push_back("");
    }
    std::string& line = lines_[cy_];
    cx_ = std::clamp(cx_, 0, static_cast<int>(line.size()));
    line.insert(line.begin() + cx_, c);
    ++cx_;
    dirty_ = true;
}

void Buffer::insertNewline() {
    if (cy_ >= static_cast<int>(lines_.size())) {
        return;
    }
    std::string& current = lines_[cy_];
    cx_ = std::clamp(cx_, 0, static_cast<int>(current.size()));

    std::string trailing = current.substr(cx_);
    current.erase(cx_);

    lines_.insert(lines_.begin() + cy_ + 1, std::move(trailing));
    ++cy_;
    cx_ = 0;
    dirty_ = true;
}

void Buffer::deleteChar() {
    if (cy_ >= static_cast<int>(lines_.size())) {
        return;
    }
    if (cx_ == 0 && cy_ == 0) {
        return;
    }

    if (cx_ > 0) {
        std::string& line = lines_[cy_];
        cx_ = std::min(cx_, static_cast<int>(line.size()));
        line.erase(line.begin() + cx_ - 1);
        --cx_;
        dirty_ = true;
    } else {
        int prev_len = static_cast<int>(lines_[cy_ - 1].size());
        lines_[cy_ - 1] += lines_[cy_];
        lines_.erase(lines_.begin() + cy_);
        --cy_;
        cx_ = prev_len;
        dirty_ = true;
    }
}

void Buffer::deleteForward() {
    if (cy_ >= static_cast<int>(lines_.size())) {
        return;
    }
    std::string& line = lines_[cy_];
    if (cx_ < static_cast<int>(line.size())) {
        line.erase(line.begin() + cx_);
        dirty_ = true;
    } else if (cy_ + 1 < static_cast<int>(lines_.size())) {
        line += lines_[cy_ + 1];
        lines_.erase(lines_.begin() + cy_ + 1);
        dirty_ = true;
    }
}

void Buffer::moveCursor(int key, int /*screen_rows*/, int /*screen_cols*/) {
    int max_row = static_cast<int>(lines_.size()) - 1;

    switch (key) {
        case ARROW_LEFT:
            if (cx_ > 0) {
                --cx_;
            } else if (cy_ > 0) {
                --cy_;
                cx_ = static_cast<int>(lines_[cy_].size());
            }
            break;
        case ARROW_RIGHT:
            if (cy_ <= max_row && cx_ < static_cast<int>(lines_[cy_].size())) {
                ++cx_;
            } else if (cy_ < max_row) {
                ++cy_;
                cx_ = 0;
            }
            break;
        case ARROW_UP:
            if (cy_ > 0) {
                --cy_;
            }
            break;
        case ARROW_DOWN:
            if (cy_ < max_row) {
                ++cy_;
            }
            break;
        case HOME_KEY:
            cx_ = 0;
            break;
        case END_KEY:
            if (cy_ <= max_row) {
                cx_ = static_cast<int>(lines_[cy_].size());
            }
            break;
    }

    int line_len = (cy_ <= max_row) ? static_cast<int>(lines_[cy_].size()) : 0;
    if (cx_ > line_len) {
        cx_ = line_len;
    }
}

void Buffer::scroll(int screen_rows, int screen_cols) {
    if (cy_ < row_offset_) {
        row_offset_ = cy_;
    }
    if (cy_ >= row_offset_ + screen_rows) {
        row_offset_ = cy_ - screen_rows + 1;
    }

    if (cx_ < col_offset_) {
        col_offset_ = cx_;
    }
    if (cx_ >= col_offset_ + screen_cols) {
        col_offset_ = cx_ - screen_cols + 1;
    }
}

} // namespace kikoo