#include "../../include/DatabaseAPI.hpp"
#include <stdexcept>

void DatabaseApi::close()
{
    if (!opened)
        throw std::runtime_error("No database is currently open");

    dataFile.close();
    opened = false;
    
    currentDatabase.clear();
    index.clear();
}