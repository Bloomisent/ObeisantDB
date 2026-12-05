#include <iostream>
#include <vector>
#include <string>

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

int getKey();

int askQuestion(const std::string& question, const std::vector<std::string>& options);
