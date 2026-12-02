#include "../../include/DatabaseCli.hpp"

void DatabaseCli::ExecuteCommand(vector<string> &tokens)
{
    try
    {
        const string &cmd = tokens[0];

        if (cmd == "OPEN")
            this->dbAPI.open(tokens[1]);
        else if (cmd == "CREATE")
            this->dbAPI.create(tokens[1]);
        else if (cmd == "CLOSE")
            this->dbAPI.close();
        else if (cmd == "PUT")
            this->dbAPI.put(tokens[1], tokens[2]);
        else if (cmd == "GET")
            this->dbAPI.get(tokens[1]);
        else if (cmd == "DELETE")
            this->dbAPI.delete_key(tokens[1]);
        else if (cmd == "EXIT")
        {
            this->dbAPI.close();
            exit(0);
        }
        else if (cmd == "HELP" || cmd == "--help")
            this->DisplayHelp();
    }
    catch (exception &err)
    {
        cout << err.what() << endl;
    }
}