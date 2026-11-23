#include "../../include/DatabaseCli.hpp"

//  available Cli Commands 

DatabaseCli::DatabaseCli()
{
    Cli_Commands_Set.insert("CREATE");
    Cli_Commands_Set.insert("OPEN");
    Cli_Commands_Set.insert("CLOSE");
    Cli_Commands_Set.insert("PUT");
    Cli_Commands_Set.insert("GET");
    Cli_Commands_Set.insert("DELETE");
    Cli_Commands_Set.insert("EXISTS");
    Cli_Commands_Set.insert("--help");
    Cli_Commands_Set.insert("HELP");
}

int main(int ac, char *av[])
{

    DatabaseCli Cli;

    if (ac == 2 && !std::strcmp("--help", av[1]))
        Cli.DisplayHelp();
    if (ac != 1)
        Cli.DisplayError("enter valid arguments", ExitGeneralError);

    // start cli event loop
    string line;
    while (true)
    {
        cout << "rmoudb> ";
        
        if (!getline(cin, line))
        {
            std::cout << "\nBye\n";
            break;
        }
        
        vector<string>tokens;
        std::istringstream iss(line);
        std::string token;

        while (iss >> token)
            tokens.push_back(token);
        
        if (tokens.empty())
            continue;

        if (Cli.QueryParser(tokens))
        {
            // Executing Queries
            Cli.ExecuteCommand(tokens);
        }
    }
    return 0;
}