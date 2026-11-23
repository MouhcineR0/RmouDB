#include "../../include/DatabaseCli.hpp"

bool DatabaseCli::isValidCommand(string token)
{
    return this->getCli_Commands_Set().find(token) != this->getCli_Commands_Set().end();
}

void DatabaseCli::DisplayError(const string &error, int ExitStatus)
{
    cerr << "Error: " << error << endl;
    exit(ExitStatus);
};