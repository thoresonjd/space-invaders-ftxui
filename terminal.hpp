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

/**
 * @brief Raw terminal state handler.
 */
class Terminal {
private:

    /**
     * @brief The original terminal attributes.
     */
    termios original_termios;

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

#endif // __linux__

#endif // TERMINAL_HPP
