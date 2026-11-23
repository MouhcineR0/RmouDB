#include "../../include/DatabaseCli.hpp"

void DatabaseCli::ExecuteCommand(vector<string> &tokens)
{
    const string &cmd = tokens[0];
    cout << cmd << endl;
    // if (cmd == "OPEN")
    // {
    //     this->dbAPI.open(tokens[1]);
    // }
    // else if (cmd == "CREATE")
    // {
    //     this->dbAPI.create(tokens[1]);
    // }
    // else if (cmd == "CLOSE")
    // {
    //     this->dbAPI.close();
    // }
}