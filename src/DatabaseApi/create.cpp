#include "../../include/DatabaseAPI.hpp"

bool DatabaseApi::create(const std::string &name)
{
    if (name.empty() || name.find_first_not_of(
            "abcdefghijklmnopqrstuvwxyz"
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "0123456789_-") != std::string::npos)
        throw std::invalid_argument("Invalid database name");

    filesystem::path dbPath = rootPath / name;
    if (filesystem::exists(dbPath))
        throw std::runtime_error("Database already exists");

}