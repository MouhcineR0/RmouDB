#include "../../include/DatabaseCli.hpp"

void DatabaseCli::DisplayHelp()
{
    cout <<
    R"(ForgeDB - Available Commands inside the CLI

  CREATE <db>          Create a new database
  OPEN <db>            Open an existing database
  CLOSE                Close current database

  PUT <key> <value>    Insert or update a key
  GET <key>            Retrieve a value
  DELETE <key>         Delete a key
  EXISTS <key>         Check if a key exists

  HELP, --help         Show this help message
  EXIT                 Exit ForgeDB)"
  
  << endl;
  exit(ExitSuccess);
}