#include "/home/felipec/carpeta/hitov/tools/keyboard/KB_Detection.hpp"
/*for non blocking keyboard input 
https://devgex.com/es/article/00058000
https://stackoverflow.com/questions/448944/c-non-blocking-keyboard-input
https://linuxvox.com/blog/using-kbhit-and-getch-on-linux/
*/
KeyBoardDetector::KeyBoardDetector(int input_char): input(input_char) {
    int flags = fcntl(input, F_GETFL, 0);
    fcntl(input, F_SETFL, flags | O_NONBLOCK);
    if (tcgetattr(input, &original_terminal_settings) == 0) {
        struct termios new_settings = original_terminal_settings;
        new_settings.c_lflag &= ~(ICANON | ECHO); //character hidden and dont wait for confirmation with enter
        tcsetattr(input, TCSANOW, &new_settings);
        init = true;
    }
}

KeyBoardDetector::~KeyBoardDetector() {
    if (init) {
        tcsetattr(input, TCSANOW, &original_terminal_settings);
    }
}

KeyAction KeyBoardDetector::keyPoll() {
    char ch = 0;
    if(read(input, &ch, 1) <= 0) {
        return KeyAction::NONE;
    }
    if(ch == 's' || ch == 'S' || ch == '\n' || ch == '\r') {
        return KeyAction::START;
    }
    if(ch == 'q' || ch == 'Q') {
        return KeyAction::QUIT;
    }
    if(ch == 'o' || ch == 'O'){
        return KeyAction::OFF;
    }
    if (ch == 27) { //ASCII code for ESC
        char next;
        if (read(input, &next, 1) <= 0) {
            return KeyAction::QUIT;
        }
        return KeyAction::NONE;// if there is a character after ESC its a special function (F1-F12, arrows)
    }
    return KeyAction::NONE;
}



