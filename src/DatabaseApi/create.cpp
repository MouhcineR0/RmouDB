#include "../../include/DatabaseAPI.hpp"
#include <stdexcept>

void DatabaseApi::create(const string& name)
{
    if (name.empty() ||
        name.find_first_not_of(
            "abcdefghijklmnopqrstuvwxyz"
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "0123456789_-") != string::npos)
        throw invalid_argument("Invalid database name");

    filesystem::path dbPath = rootPath / name;

    if (filesystem::exists(dbPath))
        throw runtime_error("Database already exists");

    filesystem::create_directories(dbPath);

    ofstream metadata(dbPath / "metadata");
    if (!metadata)
        throw runtime_error("Cannot create metadata");

    metadata << "RMOUD B 1\n";
    metadata.close();

    ofstream data(dbPath / "data.log", ios::binary);
    if (!data)
        throw runtime_error("Cannot create data file");
}