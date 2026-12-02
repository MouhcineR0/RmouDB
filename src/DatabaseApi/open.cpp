#include "../../include/DatabaseAPI.hpp"

void DatabaseApi::open(const string &name)
{
    if (opened)
        throw runtime_error("Close the current database first");

    if (name.empty() ||
        name.find_first_not_of(
            "abcdefghijklmnopqrstuvwxyz"
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "0123456789_-") != string::npos)
    {
        throw invalid_argument("Invalid database name");
    }

    filesystem::path dbPath = rootPath / name;

    if (!filesystem::exists(dbPath) || !filesystem::is_directory(dbPath))
        throw runtime_error("Database not found");

    ifstream metadata(dbPath / "metadata");
    string signature;

    if (!getline(metadata, signature) || signature != "RMOUD B 1")
        throw runtime_error("Invalid database metadata");

    dataFile.open(dbPath / "data.log", ios::in | ios::out | ios::binary);
    
    if (!dataFile.is_open())
        throw runtime_error("Cannot open database data file");

    // load records on index hash table
    this->LoadRecords();

    cout << "database " << name << " opened"<< endl;
    currentDatabase = name;
    opened = true;
}