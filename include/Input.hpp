#pragma once

namespace kikoo {

enum Key {
    KEY_NULL = 0,
    CTRL_Q = 17,
    CTRL_S = 19,
    ENTER = 13,
    BACKSPACE = 127,
    ARROW_LEFT = 1000,
    ARROW_RIGHT,
    ARROW_UP,
    ARROW_DOWN,
    DEL_KEY,
    HOME_KEY,
    END_KEY
};

int readKey();

} // namespace kikoo