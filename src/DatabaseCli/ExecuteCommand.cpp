#include "../../include/DatabaseCli.hpp"

void DatabaseCli::ExecuteCommand(vector<string> &tokens)
{
    try
    {
        const string &cmd = tokens[0];

        if (cmd == "OPEN")
            this->dbAPI.open(tokens[1]);
        if (cmd == "CREATE")
            this->dbAPI.create(tokens[1]);
        // else if (cmd == "CLOSE")
        // {
        //     this->dbAPI.close();
        // }
    }
    catch (exception &err)
    {
        cout << err.what() << endl;
    }
}