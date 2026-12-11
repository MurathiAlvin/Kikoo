#include "Input.hpp"

#include <cerrno>
#include <unistd.h>

namespace kikoo {

int readKey() {
    int nread = 0;
    char c = '\0';

    while ((nread = static_cast<int>(read(STDIN_FILENO, &c, 1))) != 1) {
        if (nread == -1 && errno != EAGAIN) {
            return KEY_NULL;
        }
        if (nread == 0) {
            return KEY_NULL;
        }
    }

    if (c != '\x1b') {
        return static_cast<unsigned char>(c);
    }

    char seq[3] = {'\0', '\0', '\0'};
    if (read(STDIN_FILENO, &seq[0], 1) != 1) {
        return '\x1b';
    }
    if (read(STDIN_FILENO, &seq[1], 1) != 1) {
        return '\x1b';
    }

    if (seq[0] == '[') {
        if (seq[1] >= '0' && seq[1] <= '9') {
            if (read(STDIN_FILENO, &seq[2], 1) != 1) {
                return '\x1b';
            }
            if (seq[2] == '~') {
                switch (seq[1]) {
                    case '1':
                    case '7':
                        return HOME_KEY;
                    case '3':
                        return DEL_KEY;
                    case '4':
                    case '8':
                        return END_KEY;
                }
            }
        } else {
            switch (seq[1]) {
                case 'A':
                    return ARROW_UP;
                case 'B':
                    return ARROW_DOWN;
                case 'C':
                    return ARROW_RIGHT;
                case 'D':
                    return ARROW_LEFT;
                case 'H':
                    return HOME_KEY;
                case 'F':
                    return END_KEY;
            }
        }
    } else if (seq[0] == 'O') {
        switch (seq[1]) {
            case 'H':
                return HOME_KEY;
            case 'F':
                return END_KEY;
        }
    }

    return '\x1b';
}

} // namespace kikoo