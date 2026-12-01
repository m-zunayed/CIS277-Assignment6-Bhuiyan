#include "RoomDictionary.h"
#include <algorithm>

RoomDictionary::RoomDictionary(std::size_t bucketCount)
    : buckets_(bucketCount)
{
}

// Returns the home bucket for the given key.
std::size_t RoomDictionary::indexFor(unsigned key) const
{
    return key % bucketCount();
}

bool RoomDictionary::put(unsigned key, const std::string& value)
{
    auto& bucket = buckets_[indexFor(key)];

    for (auto& [storedKey, storedValue] : bucket)
    {
        if (storedKey == key)
        {
            storedValue = value;
            return false;
        }
    }

    bucket.emplace_back(key, value);
    ++entryCount_;
    return true;
}

std::optional<std::string> RoomDictionary::find(unsigned key) const
{
    const auto& bucket = buckets_[indexFor(key)];

    for (const auto& [storedKey, value] : bucket)
    {
        if (storedKey == key)
        {
            return value;
        }
    }

    return std::nullopt;
}

bool RoomDictionary::erase(unsigned key)
{
    auto& bucket = buckets_[indexFor(key)];

    if (std::erase_if(bucket, [key](const Entry& entry) {
        return entry.first == key;
    }) != 0)
    {
        --entryCount_;
        return true;
    }

    return false;
}

std::size_t RoomDictionary::size() const
{
    return entryCount_;
}

std::size_t RoomDictionary::bucketCount() const
{
    return buckets_.size();
}