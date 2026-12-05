#include <iostream>
#include <fstream>
#include <map>
#include <string>

#include <cstdlib>

#include "include/utilities.hpp"

std::map<std::string, std::string> data = {
    {"ROOT","ROOT"}
};

std::string current_database = "";
bool no_db = true;

std::string question  =  "Options:";
std::vector<std::string> options = {
    "Open Database",
    "Save Database",
    "Write to Database",
    "Script Database",
    "Exit (Does not save work)"
};

std::string mode = "";

int main() {
    std::cout << "Welcome to ObeisantDB!\n";

    while (true) {
        int choice = askQuestion(question, options);

        switch (choice) { // do sum shit here when you dont want the placeholder no more
            case 0: {
               mode = "open";
               break;
            }
            case 1: {
               mode = "save";
               break;
            }
            case 2: {
               mode = "write";
               break;
            }
            case 3: {
               mode = "script";
               break;
            }
            case 4: {
               mode = "exit";
               break;
            }
        };
        if (mode == "exit") {
           std::cout << "Exiting!\n";
           exit(EXIT_SUCCESS);
        }
    }
    return 0;
}
