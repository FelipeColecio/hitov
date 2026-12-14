#pragma once
#include <termios.h>
#include <cstdint>
#include <fcntl.h>
#include <unistd.h>

enum class KeyAction:uint8_t { NONE, OFF, START, QUIT };

class KeyBoardDetector {
public:
    KeyBoardDetector(int input_char = STDIN_FILENO);
    ~KeyBoardDetector();
    KeyAction keyPoll();
private:
    struct termios original_terminal_settings;
    bool init = false;
    int input;
};