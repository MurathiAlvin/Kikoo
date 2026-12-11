# kikoo

A lightweight, dependency-free terminal text editor written in C++20 for Linux. Built directly on POSIX terminal APIs (`<termios.h>`, `<unistd.h>`, `<sys/ioctl.h>`) and ANSI escape sequences without external UI libraries like `ncurses`.

## Features

  **RAII Raw Terminal Mode:** Disables canonical line buffering, echo, and flow control while restoring original terminal attributes on exit or error.
  **Escape Sequence Input Parser:** Maps control keys (`Ctrl+S`, `Ctrl+Q`), navigation keys (Arrow keys, `Home`, `End`), and editing keys (`Enter`, `Backspace`, `Delete`).
  **Line-Based Document Buffer:** Stores text as `std::vector<std::string>` with cursor tracking, viewport scrolling, unsaved-change tracking, and file loading/saving.
   **Single-Flush Frame Renderer:** Buffers ANSI escape sequences into a single string before writing to `stdout` to minimize screen flicker.

## Project Structure

```text
kikoo/
├── Makefile
├── include/
│   ├── Terminal.hpp
│   ├── Input.hpp
│   ├── Buffer.hpp
│   └── Renderer.hpp
├── src/
│   ├── main.cpp
│   ├── Terminal.cpp
│   ├── Input.cpp
│   ├── Buffer.cpp
│   └── Renderer.cpp
└── README.md
