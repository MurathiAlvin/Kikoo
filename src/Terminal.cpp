#include "Terminal.hpp"

#include <stdexcept>
#include <sys/ioctl.h>
#include <unistd.h>

namespace kikoo {

Terminal::Terminal() {
    enableRawMode();
}

Terminal::~Terminal() {
    disableRawMode();
}

void Terminal::enableRawMode() {
    if (raw_enabled_) {
        return;
    }
    if (tcgetattr(STDIN_FILENO, &orig_termios_) == -1) {
        throw std::runtime_error("Failed to read terminal attributes (tcgetattr)");
    }

    termios raw = orig_termios_;
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) {
        throw std::runtime_error("Failed to enable raw mode (tcsetattr)");
    }
    raw_enabled_ = true;
}

void Terminal::disableRawMode() {
    if (!raw_enabled_) {
        return;
    }
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios_);
    raw_enabled_ = false;
}

std::pair<int, int> Terminal::getWindowSize() const {
    winsize ws{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0) {
        return {24, 80};
    }
    return {static_cast<int>(ws.ws_row), static_cast<int>(ws.ws_col)};
}

} // namespace kikoo