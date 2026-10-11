/**
 * @file terminal.hpp
 * @brief Terminal handling utility class.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef TERMINAL_HPP
#define TERMINAL_HPP

#ifdef __linux__
#include <termios.h>
#elifdef _MSC_VER
#include <windows.h>
#endif

/**
 * @brief Raw terminal state handler.
 */
class Terminal {
private:

#ifdef __linux__

    /**
     * @brief The original terminal attributes.
     */
    termios original_termios;

#elifdef _MSC_VER

    /**
     * @brief The original terminal mode.
     */
    DWORD original_mode = 0;

    /**
     * @brief A handle to STDIN.
     */
    HANDLE stdin_handle;

#endif

    /**
     * @brief Configure a raw terminal (no echo, noncanonical mode).
     */
    void set_terminal_raw() noexcept;

    /**
     * @brief Configure the terminal to use its original attributes.
     */
    void set_terminal_original() noexcept;

public:

    /**
     * @brief Construct a Terminal object; configure a raw terminal.
     */
    Terminal() noexcept;

    /**
     * @brief Destroy a Terminal object; reset the terminal.
      */
    ~Terminal();

};

#endif // TERMINAL_HPP
