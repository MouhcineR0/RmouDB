#pragma once

#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include <unordered_set>
#include <sstream>
#include <stdexcept>

#include "DatabaseAPI.hpp"

using namespace std;

#define endl '\n'

enum Cli_Commands
{
    CREATE,
    OPEN,
    CLOSE,
    PUT,
    GET,
    DELETE,
    EXISTS,
    EXIT,
    // INVALID
};

#define ExitGeneralError 1
#define ExitSuccess 0
#define CommandNotExecutable 126

class DatabaseCli
{
private:
    DatabaseApi dbAPI;
    std::unordered_set<string> Cli_Commands_Set;

public:
    DatabaseCli();

    void DisplayHelp();
    // Cli Errors displayer
    void DisplayError(const string &error, int ExitStatus);
    // valid starting commands -- no checking arguments yet
    bool isValidCommand(string token);
    // checking valid query
    bool QueryParser(vector<string> &tokens);
    // Calling dbAPI commands
    void ExecuteCommand(vector<string> &tokens);

    // getters
    const unordered_set<string> &getCli_Commands_Set() const
    {
        return Cli_Commands_Set;
    }
};