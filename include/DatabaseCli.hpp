#pragma once

#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include <unordered_set>
#include <sstream>

using namespace std;

// #define endl '\n'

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
        std::unordered_set<string> Cli_Commands_Set;

    public:

        DatabaseCli();

        void DisplayHelp();

        // Cli Errors displayer
        void DisplayError(const string &error, int ExitStatus)
        {
            cerr << "Error: " << error << endl;
            exit(ExitStatus);
        };

        const unordered_set<string> &getCli_Commands_Set() const
        {
            return Cli_Commands_Set;
        }

};