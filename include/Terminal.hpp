#pragma once

#include <termios.h>
#include <utility>

namespace kikoo {

class Terminal {
public:
    Terminal();
    ~Terminal();

    Terminal(const Terminal&) = delete;
    Terminal& operator=(const Terminal&) = delete;

    void enableRawMode();
    void disableRawMode();
    std::pair<int, int> getWindowSize() const;

private:
    termios orig_termios_{};
    bool raw_enabled_{false};
};

} // namespace kikoo