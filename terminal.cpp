/**
 * @file terminal.cpp
 * @brief Terminal handling utility class.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "terminal.hpp"
#ifdef __linux__
#include <termios.h>
#include <unistd.h>
#elifdef _MSC_VER
#include <windows.h>
#endif

Terminal::Terminal() noexcept {
    set_terminal_raw();
}

Terminal::~Terminal() {
    set_terminal_original();
}

void Terminal::set_terminal_raw() noexcept {
#ifdef __linux__
    tcgetattr(STDIN_FILENO, &original_termios);
    struct termios raw_termios = original_termios;
    raw_termios.c_lflag &= ~static_cast<tcflag_t>(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_termios);
#elifdef _MSC_VER
    stdin_handle = GetStdHandle(STD_INPUT_HANDLE);
    GetConsoleMode(stdin_handle, &original_mode);
    DWORD raw_mode = original_mode &
        ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT | ENABLE_PROCESSED_INPUT);
    SetConsoleMode(stdin_handle, raw_mode);
#endif
}

void Terminal::set_terminal_original() noexcept {
#ifdef __linux__
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios);
#elifdef _MSC_VER
    SetConsoleMode(stdin_handle, original_mode);
#endif
}

