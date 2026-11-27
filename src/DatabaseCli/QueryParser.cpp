#include "../../include/DatabaseCli.hpp"


bool DatabaseCli::QueryParser(vector<string> &tokens)
{
    try
    {
        if (tokens.empty())
            return false;

        const string &cmd = tokens[0];

        if (cmd == "OPEN")
        {
            cout << "here" << endl;
            if (tokens.size() != 2)
                throw invalid_argument("Usage: OPEN <database_name>");
        }
        else if (cmd == "CREATE")
        {
            if (tokens.size() != 2)
                throw invalid_argument("Usage: CREATE <database_name>");
        }
        else if (cmd == "CLOSE")
        {
            if (tokens.size() != 1)
                throw invalid_argument("Usage: CLOSE");
        }
        else if (cmd == "PUT")
        {
            if (tokens.size() != 3)
                throw invalid_argument("Usage: PUT <key> <value>");
        }
        else if (cmd == "GET")
        {
            if (tokens.size() != 2)
                throw invalid_argument("Usage: GET <key>");
        }
        else if (cmd == "DELETE")
        {
            if (tokens.size() != 2)
                throw invalid_argument("Usage: DELETE <key>");
        }
        else if (cmd == "EXISTS")
        {
            if (tokens.size() != 2)
                throw invalid_argument("Usage: EXISTS <key>");
        }
        else if (cmd == "EXIT" || cmd == "CLOSE" ||
                 cmd == "HELP" || cmd == "--help")
        {
            if (tokens.size() != 1)
                throw invalid_argument("Usage: " + cmd);
        }
        else
        {
            throw invalid_argument("Unknown command: " + cmd);
        }

        return true;
    }
    catch (const exception &err)
    {
        cout << "Error: " << err.what() << '\n';
        return false;
    }
}