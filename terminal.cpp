/**
 * @file terminal.cpp
 * @brief Terminal handling utility class.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#ifdef __linux__

#include "terminal.hpp"
#include <termios.h>
#include <unistd.h>

Terminal::Terminal() noexcept {
    set_terminal_raw();
}

Terminal::~Terminal() {
    set_terminal_original();
}

void Terminal::set_terminal_raw() noexcept {
    tcgetattr(STDIN_FILENO, &original_termios);
    struct termios raw_termios = original_termios;
    raw_termios.c_lflag &= ~static_cast<tcflag_t>(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_termios);
}

void Terminal::set_terminal_original() noexcept {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios);
}

#endif // __linux__
