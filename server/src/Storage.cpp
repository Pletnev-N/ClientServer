#include "Storage.h"

Storage::Storage()
{
    data["hello"] = "world";
    data["foo"] = "bar";
    data["x"] = "y";
    data["qqqqqqqqqqqqqqqqqq"] = "q";
}

std::string Storage::Get(const std::string& key)
{
    std::shared_lock lock(mutex);

    auto it = data.find(key);
    if (it == data.end())
    {
        return "";
    }
    return it->second;
}

void Storage::Set(const std::string& key, const std::string& val)
{
    std::unique_lock lock(mutex);
    data[key] = val;
}