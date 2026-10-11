/**
 * @file terminal.cpp
 * @brief Terminal handling utility class.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "terminal.hpp"
#include <cctype>
#ifdef __linux__
#include <termios.h>
#include <poll.h>
#include <unistd.h>
#elifdef _MSC_VER
#include <conio.h>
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

Terminal::Action Terminal::character_to_action(
    const char character
) const noexcept {
    switch (static_cast<char>(std::toupper(character))) {
        case 'Q': return Action::Quit;
        case 'A': return Action::MoveLeft;
        case 'D': return Action::MoveRight;
        case ' ': return Action::FireBullet;
    }
    return Action::None;
}

Terminal::Action Terminal::read_keyboard_input() noexcept {
#ifdef __linux__
    pollfd fds;
    fds.fd = STDIN_FILENO;
    fds.events = POLLIN;
    if (poll(&fds, 1, 0) > 0) {
        char c;
        if (read(STDIN_FILENO, &c, 1) > -1) {
            return character_to_action(c);
        }
    }
#elifdef _MSC_VER
    if (_kbhit()) {
        char c = static_cast<char>(_getch());
        return character_to_action(c);
    }
#endif
    return Action::None;
}
