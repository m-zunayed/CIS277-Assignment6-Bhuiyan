#include "RoomDictionary.h"
#include <iostream>

static void printPut(RoomDictionary& rooms, unsigned key,
                     const std::string& value)
{
    const bool inserted = rooms.put(key, value);

    std::cout << "Put " << key << ", " << value
              << " (bucket " << key % rooms.bucketCount() << "): "
              << inserted << ", size = " << rooms.size() << '\n';
}

static void printLookup(const RoomDictionary& rooms, unsigned key)
{
    const auto value = rooms.find(key);

    std::cout << "Find " << key << ": "
              << value.value_or("not found")
              << ", size = " << rooms.size() << '\n';
}

static void printErase(RoomDictionary& rooms, unsigned key)
{
    const bool removed = rooms.erase(key);

    std::cout << "Erase " << key << ": "
              << removed << ", size = " << rooms.size() << '\n';
}

int main()
{
    RoomDictionary rooms;
    std::cout << std::boolalpha;

    std::cout << "Initial size: " << rooms.size() << '\n';
    std::cout << "Bucket count: " << rooms.bucketCount() << "\n\n";

    printPut(rooms, 10, "Library");
    printPut(rooms, 17, "Tutoring");
    printPut(rooms, 11, "Cafeteria");
    printPut(rooms, 24, "Computer Lab");

    std::cout << '\n';
    printLookup(rooms, 17);
    printLookup(rooms, 31);

    std::cout << '\n';
    printPut(rooms, 17, "Math Center");
    printLookup(rooms, 17);

    std::cout << '\n';
    printErase(rooms, 17);
    printLookup(rooms, 17);
    printLookup(rooms, 10);
    printLookup(rooms, 24);

    std::cout << '\n';
    printErase(rooms, 17);
    printPut(rooms, 17, "Advising");
    printLookup(rooms, 17);

    return 0;
}