#include "Renderer.hpp"

#include <algorithm>
#include <cstdio>
#include <string>
#include <unistd.h>

namespace kikoo {

void Renderer::render(const Buffer& buf, int rows, int cols) const {
    int text_rows = std::max(1, rows - 2);
    std::string out;
    out.reserve(static_cast<std::size_t>(rows) * static_cast<std::size_t>(cols) + 128);

    out += "\x1b[?25l";
    out += "\x1b[H";

    const auto& lines = buf.lines();
    int row_off = buf.rowOffset();
    int col_off = buf.colOffset();

    for (int r = 0; r < text_rows; ++r) {
        int file_row = row_off + r;
        if (file_row < static_cast<int>(lines.size())) {
            const std::string& line = lines[file_row];
            int len = 0;
            if (col_off < static_cast<int>(line.size())) {
                len = std::min(cols, static_cast<int>(line.size()) - col_off);
                out.append(line.data() + col_off, static_cast<std::size_t>(len));
            }
        } else {
            out += '~';
        }
        out += "\x1b[K\r\n";
    }

    // Status bar
    out += "\x1b[7m";
    std::string left = " " + buf.filename() + (buf.isDirty() ? " [modified]" : "");
    std::string right = "Ln " + std::to_string(buf.cy() + 1) + ", Col " + std::to_string(buf.cx() + 1) + " ";

    if (static_cast<int>(left.size()) > cols) {
        left.resize(static_cast<std::size_t>(cols));
    }
    out += left;
    int pad = cols - static_cast<int>(left.size()) - static_cast<int>(right.size());
    if (pad > 0) {
        out.append(static_cast<std::size_t>(pad), ' ');
        out += right;
    }
    out += "\x1b[m\x1b[K\r\n";

    // Status message line
    std::string msg = buf.statusMessage();
    if (static_cast<int>(msg.size()) > cols) {
        msg.resize(static_cast<std::size_t>(cols));
    }
    out += msg;
    out += "\x1b[K";

    // Position cursor inside viewport
    int cur_y = std::clamp(buf.cy() - row_off, 0, text_rows - 1) + 1;
    int cur_x = std::clamp(buf.cx() - col_off, 0, std::max(0, cols - 1)) + 1;

    char cursor_pos[32];
    std::snprintf(cursor_pos, sizeof(cursor_pos), "\x1b[%d;%dH", cur_y, cur_x);
    out += cursor_pos;
    out += "\x1b[?25h";

    write(STDOUT_FILENO, out.data(), out.size());
}

} // namespace kikoo