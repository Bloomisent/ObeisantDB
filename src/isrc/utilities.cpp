#include <iostream>
#include <vector>
#include <string>

#include "../include/utilities.hpp"

int getKey() {
#ifdef _WIN32
    int ch = _getch();
    if (ch == 0 || ch == 224) { // Arrow key prefix on Windows
        switch (_getch()) {
            case 72: return 'U'; // Up
            case 80: return 'D'; // Down
        }
    }
    return ch;
#else
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    int ch = getchar();
    if (ch == 27) {
        if (getchar() == '[') {
            switch (getchar()) {
                case 'A': ch = 'U'; break; // Up
                case 'B': ch = 'D'; break; // Down
            }
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

int askQuestion(const std::string& question, const std::vector<std::string>& options) {
    int selected = 0;
    int numOptions = static_cast<int>(options.size());

    std::cout << "\033[?25l";

    while (true) {
        std::cout << "\033[1m" << question << "\033[0m\n"; // Bold question

        for (int i = 0; i < numOptions; ++i) {
            if (i == selected) {
                // Highlight selected option in cyan with an arrow
                std::cout << "  \033[36m> " << options[i] << "\033[0m\n";
            } else {
                std::cout << "    " << options[i] << "\n";
            }
        }

        int key = getKey();

        if (key == 'U' || key == 'w' || key == 'W') {
            selected = (selected - 1 + numOptions) % numOptions;
        } else if (key == 'D' || key == 's' || key == 'S') {
            selected = (selected + 1) % numOptions;
        } else if (key == '\n' || key == '\r') { // Enter key
            break;
        }

        std::cout << "\033[" << (numOptions + 1) << "A";
    }

    std::cout << "\033[?25h";
    return selected;
}
