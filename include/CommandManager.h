#pragma once

#include <string>

class CommandManager {
public:
    bool handleCommand(const std::string& input);

private:
    void showHelp();
    void openApplication(const std::string& appName);
    void openUrl(const std::string& url);

    std::string trim(const std::string& text);
    std::string toLower(std::string text);
    std::string urlEncode(const std::string& text);
    bool startsWith(const std::string& text, const std::string& prefix);
    void runSystemCommand(const std::string& command);
};