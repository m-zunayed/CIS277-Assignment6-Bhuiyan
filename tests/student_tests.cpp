#include "RoomDictionary.h"
#include <iostream>

static int failures = 0;

static void check(const char* name, bool passed)
{
    std::cout << name << ": " << (passed ? "PASS" : "FAIL") << '\n';

    if (!passed)
    {
        ++failures;
    }
}

int main()
{
    RoomDictionary rooms;

    check("Empty directory",
          rooms.size() == 0 && rooms.bucketCount() == 7);

    check("Empty lookup", !rooms.find(31).has_value());
    check("Empty erase", !rooms.erase(31) && rooms.size() == 0);

    check("Insert 10", rooms.put(10, "Library") && rooms.size() == 1);
    check("Insert 17", rooms.put(17, "Tutoring") && rooms.size() == 2);
    check("Insert 11", rooms.put(11, "Cafeteria") && rooms.size() == 3);
    check("Insert 24", rooms.put(24, "Computer Lab") && rooms.size() == 4);

    check("Find 17", rooms.find(17) == "Tutoring" && rooms.size() == 4);
    check("Find missing 31", !rooms.find(31).has_value() && rooms.size() == 4);

    check("Update 17",
          !rooms.put(17, "Math Center") &&
          rooms.find(17) == "Math Center" && rooms.size() == 4);

    check("Erase 17",
          rooms.erase(17) && !rooms.find(17).has_value() &&
          rooms.size() == 3);

    check("Collision neighbors remain",
          rooms.find(10) == "Library" &&
          rooms.find(24) == "Computer Lab" && rooms.size() == 3);

    check("Repeated erase", !rooms.erase(17) && rooms.size() == 3);

    check("Reinsert 17",
          rooms.put(17, "Advising") &&
          rooms.find(17) == "Advising" && rooms.size() == 4);

    RoomDictionary changed(3);

    check("Custom bucket count", changed.bucketCount() == 3);

    check("Custom collision insertions",
          changed.put(2, "Two") &&
          changed.put(5, "Five") &&
          changed.put(8, "Eight") && changed.size() == 3);

    check("Custom middle deletion",
          changed.erase(5) && !changed.find(5).has_value() &&
          changed.size() == 2);

    check("Custom collision neighbors remain",
          changed.find(2) == "Two" &&
          changed.find(8) == "Eight" &&
          changed.bucketCount() == 3);

    check("Key zero",
          changed.put(0, "Entrance") &&
          changed.find(0) == "Entrance" && changed.size() == 3);

    check("Empty stored value", changed.put(3, "") &&
          changed.find(3).has_value() && changed.find(3)->empty());

    check("Missing differs from empty value",
          !changed.find(6).has_value());

    // Changed-input case: different keys can have the same value.
    RoomDictionary extra(5);

    check("Same value with different keys",
          extra.put(1, "Office") &&
          extra.put(6, "Office") && extra.size() == 2);

    check("Update one of two matching values",
          !extra.put(1, "Lab") &&
          extra.find(1) == "Lab" &&
          extra.find(6) == "Office" && extra.size() == 2);

    check("Independent directories",
          rooms.size() == 4 && rooms.find(17) == "Advising");

    if (failures == 0)
    {
        std::cout << "\nAll student tests passed.\n";
    }

    return failures == 0 ? 0 : 1;
}