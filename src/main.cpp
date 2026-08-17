#include <iostream>
#include <string>
#include "CommandManager.h"

int main() {
    std::cout << "Desktop Pet Console v0.2\n";
    std::cout << "Type 'help' for commands.\n\n";

    CommandManager commandManager;
    std::string input;

    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);

        bool keepRunning = commandManager.handleCommand(input);

        if (!keepRunning) {
            break;
        }
    }

    std::cout << "Goodbye.\n";
    return 0;
}