#include "Buffer.hpp"
#include "Input.hpp"
#include "Renderer.hpp"
#include "Terminal.hpp"

#include <iostream>
#include <string>
#include <unistd.h>

namespace {

constexpr int QUIT_CONFIRMATIONS = 2;

} // namespace

int main(int argc, char* argv[]) {
    try {
        kikoo::Terminal terminal;
        kikoo::Buffer buffer;
        kikoo::Renderer renderer;

        if (argc >= 2) {
            buffer.loadFromFile(argv[1]);
        }

        int quit_presses = QUIT_CONFIRMATIONS;

        while (true) {
            auto [rows, cols] = terminal.getWindowSize();
            int text_rows = rows > 2 ? rows - 2 : 1;

            buffer.scroll(text_rows, cols);
            renderer.render(buffer, rows, cols);

            int key = kikoo::readKey();
            if (key == kikoo::KEY_NULL) {
                continue;
            }

            switch (key) {
                case kikoo::CTRL_Q:
                    if (buffer.isDirty() && quit_presses > 0) {
                        buffer.setStatusMessage(
                            "Unsaved changes! Press CTRL+Q again to quit without saving.");
                        --quit_presses;
                        break;
                    }
                    write(STDOUT_FILENO, "\x1b[2J\x1b[H", 7);
                    return 0;

                case kikoo::CTRL_S:
                    if (buffer.saveToFile()) {
                        buffer.setStatusMessage("Saved to " + buffer.filename());
                    } else {
                        buffer.setStatusMessage("Save failed (pass a file path on launch: ./kikoo file.txt)");
                    }
                    break;

                case kikoo::ARROW_UP:
                case kikoo::ARROW_DOWN:
                case kikoo::ARROW_LEFT:
                case kikoo::ARROW_RIGHT:
                case kikoo::HOME_KEY:
                case kikoo::END_KEY:
                    buffer.moveCursor(key, text_rows, cols);
                    break;

                case kikoo::ENTER:
                    buffer.insertNewline();
                    break;

                case kikoo::BACKSPACE:
                    buffer.deleteChar();
                    break;

                case kikoo::DEL_KEY:
                    buffer.deleteForward();
                    break;

                default:
                    if (key >= 32 && key <= 126) {
                        buffer.insertChar(static_cast<char>(key));
                    }
                    break;
            }

            if (key != kikoo::CTRL_Q) {
                quit_presses = QUIT_CONFIRMATIONS;
            }
        }
    } catch (const std::exception& ex) {
        std::cerr << "kikoo error: " << ex.what() << '\n';
        return 1;
    }
}