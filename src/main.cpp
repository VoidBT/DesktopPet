#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <cstdlib>
#include <sstream>
#include <cctype>

std::string trim(const std::string& text) {
    size_t start = text.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";

    size_t end = text.find_last_not_of(" \t\n\r");
    return text.substr(start, end - start + 1);
}

std::string toLower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return text;
}

bool startsWith(const std::string& text, const std::string& prefix) {
    return text.rfind(prefix, 0) == 0;
}

std::string urlEncode(const std::string& text) {
    std::ostringstream encoded;

    for (unsigned char c : text) {
        if (std::isalnum(c)) {
            encoded << c;
        } else if (c == ' ') {
            encoded << '+';
        } else {
            const char* hex = "0123456789ABCDEF";
            encoded << '%';
            encoded << hex[c >> 4];
            encoded << hex[c & 15];
        }
    }

    return encoded.str();
}

void runSystemCommand(const std::string& command) {
    int result = std::system(command.c_str());

    if (result != 0) {
        std::cout << "Command failed or the application was not found.\n";
    }
}

void openUrl(const std::string& url) {
#ifdef _WIN32
    std::string command = "start \"\" \"" + url + "\"";
#else
    std::string command = "xdg-open \"" + url + "\" >/dev/null 2>&1 &";
#endif

    runSystemCommand(command);
}

void openApplication(const std::string& appName) {
    std::string app = toLower(trim(appName));

#ifdef _WIN32
    std::unordered_map<std::string, std::string> apps = {
        {"notepad", "start \"\" notepad"},
        {"calculator", "start \"\" calc"},
        {"calc", "start \"\" calc"},
        {"paint", "start \"\" mspaint"},
        {"chrome", "start \"\" chrome"},
        {"edge", "start \"\" msedge"},
        {"firefox", "start \"\" firefox"},
        {"vscode", "code ."},
        {"code", "code ."}
    };
#else
    std::unordered_map<std::string, std::string> apps = {
        {"firefox", "firefox >/dev/null 2>&1 &"},
        {"chrome", "google-chrome >/dev/null 2>&1 &"},
        {"chromium", "chromium >/dev/null 2>&1 &"},
        {"vscode", "code . >/dev/null 2>&1 &"},
        {"code", "code . >/dev/null 2>&1 &"},
        {"files", "xdg-open . >/dev/null 2>&1 &"},
        {"terminal", "gnome-terminal >/dev/null 2>&1 &"},
        {"calculator", "gnome-calculator >/dev/null 2>&1 &"}
    };
#endif

    if (apps.find(app) == apps.end()) {
        std::cout << "Unknown app: " << appName << "\n";
        std::cout << "Try: open notepad, open calculator, open chrome, open vscode\n";
        return;
    }

    runSystemCommand(apps[app]);
    std::cout << "Opening " << appName << "...\n";
}

void handleCommand(const std::string& input) {
    std::string command = trim(input);
    std::string lower = toLower(command);

    if (command.empty()) {
        return;
    }

    if (lower == "help") {
        std::cout << "\nAvailable commands:\n";
        std::cout << "  open <app>\n";
        std::cout << "  google <search query>\n";
        std::cout << "  youtube <search query>\n";
        std::cout << "  url <website url>\n";
        std::cout << "  help\n";
        std::cout << "  exit\n\n";
        return;
    }

    if (lower == "exit" || lower == "quit") {
        std::cout << "Goodbye.\n";
        std::exit(0);
    }

    if (startsWith(lower, "open ")) {
        std::string appName = command.substr(5);
        openApplication(appName);
        return;
    }

    if (startsWith(lower, "google ")) {
        std::string query = command.substr(7);
        std::string url = "https://www.google.com/search?q=" + urlEncode(query);
        openUrl(url);
        std::cout << "Searching Google for: " << query << "\n";
        return;
    }

    if (startsWith(lower, "youtube ")) {
        std::string query = command.substr(8);
        std::string url = "https://www.youtube.com/results?search_query=" + urlEncode(query);
        openUrl(url);
        std::cout << "Searching YouTube for: " << query << "\n";
        return;
    }

    if (startsWith(lower, "url ")) {
        std::string url = trim(command.substr(4));

        if (!startsWith(toLower(url), "http://") && !startsWith(toLower(url), "https://")) {
            url = "https://" + url;
        }

        openUrl(url);
        std::cout << "Opening URL: " << url << "\n";
        return;
    }

    std::cout << "Unknown command. Type 'help' to see available commands.\n";
}

int main() {
    std::cout << "Desktop Pet Console v0.1\n";
    std::cout << "Type 'help' for commands.\n\n";

    std::string input;

    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);
        handleCommand(input);
    }

    return 0;
}