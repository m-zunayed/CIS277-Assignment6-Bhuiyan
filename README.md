# CIS-277 Assignment 6: Dictionary ADT and Hashing

## Student

Md Zunayed Bhuiyan

## Design

I will represent the room dictionary using a vector of buckets, where each bucket contains a vector of key-value pairs. Each pair stores a room ID and its location name. The number of buckets will be set by the constructor and will stay the same.

To select a bucket, I will use `key % bucketCount()`. For example, keys 10 and 17 both belong to bucket 3 when there are 7 buckets. This is a collision because the keys are different but have the same home bucket. Both entries will be stored in the same bucket.

For `put`, I will search the selected bucket by comparing the stored keys with the given key. If the key already exists, I will replace its value and return false without changing the entry count. If the key does not exist, I will add a new pair to the bucket, increase the entry count by one, and return true.

For `find`, I will search only the selected bucket and return a copy of the value if the key is found. If the key is missing, I will return `std::nullopt`. An empty string will still be treated as a valid stored value.

For `erase`, I will remove only the entry whose key matches the given key. The other entries in the same bucket will remain unchanged. If an entry is removed, I will decrease the entry count by one and return true. If the key is missing, I will return false without changing the dictionary.

I will keep a separate entry counter so that `size()` can return the number of stored entries in O(1) time.

### Initial Predictions

These are my predictions before running the program.

The keys will be inserted in this order:

- (10, Library): 10 % 7 = 3
- (17, Tutoring): 17 % 7 = 3
- (11, Cafeteria): 11 % 7 = 4
- (24, Computer Lab): 24 % 7 = 3

### After the Four Insertions

```
Bucket 0: []
Bucket 1: []
Bucket 2: []
Bucket 3: [(10, Library), (17, Tutoring), (24, Computer Lab)]
Bucket 4: [(11, Cafeteria)]
Bucket 5: []
Bucket 6: []
```

Predicted entry count: 4

All four insertions should return true. Keys 10, 17, and 24 share bucket 3, but each key has its own entry.

### After Updating Key 17 to Math Center

```
Bucket 0: []
Bucket 1: []
Bucket 2: []
Bucket 3: [(10, Library), (17, Math Center), (24, Computer Lab)]
Bucket 4: [(11, Cafeteria)]
Bucket 5: []
Bucket 6: []
```

Predicted entry count: 4

The update should return false because key 17 already exists. Only its value changes, so the entry count stays the same.

### After Deleting Key 17

```
Bucket 0: []
Bucket 1: []
Bucket 2: []
Bucket 3: [(10, Library), (24, Computer Lab)]
Bucket 4: [(11, Cafeteria)]
Bucket 5: []
Bucket 6: []
```

Predicted entry count: 3

The deletion should return true. Keys 10 and 24 should remain in bucket 3, and finding key 17 should return no value.

## How to Compile

Compile the room dictionary demonstration program:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDictionary.cpp -o room_directory
```

Compile the student tests:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDictionary.cpp -o student_tests
```

## How to Run

Run the room dictionary demonstration program:

```bash
./room_directory
```

Run the student tests:

```bash
./student_tests
```

Run the supplied public validator with:

```bash
python3 validate.py
```

## Tests and Results

I compiled both the demonstration program and the student tests using C++23 with `-Wall -Wextra -pedantic`. Both compiled without errors or warnings.

### Room Dictionary Demonstration

The demonstration uses the original classroom example with 7 buckets.

| Input | Expected Result | Actual Result | Status |
|---|---|---|---|
| Initial empty dictionary | Size 0, 7 buckets | Size 0, 7 buckets | PASS |
| Put (10, Library) | true, bucket 3, size 1 | true, bucket 3, size 1 | PASS |
| Put (17, Tutoring) | true, bucket 3, size 2 | true, bucket 3, size 2 | PASS |
| Put (11, Cafeteria) | true, bucket 4, size 3 | true, bucket 4, size 3 | PASS |
| Put (24, Computer Lab) | true, bucket 3, size 4 | true, bucket 3, size 4 | PASS |
| Find 17 | Tutoring, size 4 | Tutoring, size 4 | PASS |
| Find 31 | Not found, size 4 | Not found, size 4 | PASS |
| Put (17, Math Center) | false, size 4 | false, size 4 | PASS |
| Find 17 after update | Math Center, size 4 | Math Center, size 4 | PASS |
| Erase 17 | true, size 3 | true, size 3 | PASS |
| Find 17 after deletion | Not found, size 3 | Not found, size 3 | PASS |
| Find 10 | Library, size 3 | Library, size 3 | PASS |
| Find 24 | Computer Lab, size 3 | Computer Lab, size 3 | PASS |
| Erase 17 again | false, size 3 | false, size 3 | PASS |
| Put (17, Advising) | true, size 4 | true, size 4 | PASS |
| Find 17 after reinsertion | Advising, size 4 | Advising, size 4 | PASS |

All demonstration cases passed. The bucket indices and entry counts matched my initial predictions.

### Student Tests

The student tests check the original classroom sequence, different bucket counts, missing keys, key 0, empty values, and collision handling.

| Input | Expected Result | Actual Result | Status |
|---|---|---|---|
| New default dictionary | Size 0, 7 buckets | Size 0, 7 buckets | PASS |
| Find 31 in empty dictionary | `std::nullopt` | `std::nullopt` | PASS |
| Erase 31 in empty dictionary | false, size 0 | false, size 0 | PASS |
| Put (10, Library) | true, size 1 | true, size 1 | PASS |
| Put (17, Tutoring) | true, size 2 | true, size 2 | PASS |
| Put (11, Cafeteria) | true, size 3 | true, size 3 | PASS |
| Put (24, Computer Lab) | true, size 4 | true, size 4 | PASS |
| Find 17 | Tutoring, size 4 | Tutoring, size 4 | PASS |
| Find missing key 31 | `std::nullopt`, size 4 | `std::nullopt`, size 4 | PASS |
| Update 17 to Math Center | false, Math Center, size 4 | false, Math Center, size 4 | PASS |
| Erase 17 and find it | true, `std::nullopt`, size 3 | true, `std::nullopt`, size 3 | PASS |
| Find 10 and 24 after deletion | Library and Computer Lab, size 3 | Library and Computer Lab, size 3 | PASS |
| Erase 17 again | false, size 3 | false, size 3 | PASS |
| Reinsert (17, Advising) | true, Advising, size 4 | true, Advising, size 4 | PASS |
| New dictionary with 3 buckets | 3 buckets | 3 buckets | PASS |
| Put (2, Two), (5, Five), (8, Eight) | All true, size 3 | All true, size 3 | PASS |
| Erase 5 and find it | true, `std::nullopt`, size 2 | true, `std::nullopt`, size 2 | PASS |
| Find 2 and 8 after deletion | Two and Eight, 3 buckets | Two and Eight, 3 buckets | PASS |
| Put (0, Entrance) and find 0 | true, Entrance, size 3 | true, Entrance, size 3 | PASS |
| Put (3, "") and find 3 | true, present empty string | true, present empty string | PASS |
| Find missing key 6 | `std::nullopt` | `std::nullopt` | PASS |
| New 5-bucket dictionary, put (1, Office) and (6, Office) | Both true, size 2 | Both true, size 2 | PASS |
| Update key 1 to Lab | false, key 1 is Lab, key 6 is Office, size 2 | false, key 1 is Lab, key 6 is Office, size 2 | PASS |
| Check original dictionary after using other dictionaries | Size 4, key 17 is Advising | Size 4, key 17 is Advising | PASS |

All 24 student checks passed.

For my changed-input case, I used a dictionary with 5 buckets and inserted keys 1 and 6 with the same value, Office. Both keys have home bucket 1. I expected both entries to remain separate even though their values were the same. I then updated key 1 to Lab and expected key 6 to keep its original value. Both checks passed.

### Public Validator

I ran the supplied public validator with:

`python3 validate.py`

Result:

```
94/94 public checks passed
```

## Analysis Questions

### 1. Which of the four classroom keys collide with 7 buckets? Show their hash calculations. Explain why that differs from inserting key 17 twice.

The hash calculations are:

- 10 % 7 = 3
- 17 % 7 = 3
- 11 % 7 = 4
- 24 % 7 = 3

Keys 10, 17, and 24 collide because they are different keys with the same home bucket. Separate chaining allows all three entries to remain in bucket 3. Inserting key 17 twice is different because the key already exists. Its value is replaced without adding another entry or changing the entry count.

### 2. Explain how deleting 17 preserves 10 and 24 in your chaining implementation. Point to the relevant code.

In `RoomDictionary.cpp`, the `erase` function selects the bucket using `indexFor(key)` and uses `std::erase_if` with the condition `entry.first == key`.

When deleting key 17, only the entry with key 17 matches this condition. Keys 10 and 24 remain in bucket 3 because their keys do not match. The entry count decreases by one only when an entry is removed.

### 3. For a separate table with 7 slots and linear probing, insert keys 10, 17, 11, and 24 in that order. Draw slots 0–6. Delete 17 using a tombstone. Trace the slot numbers checked while looking up 24 and explain why lookup continues through the tombstone.

The insertion sequence is:

- Key 10: Slot 3 is empty, so it is inserted at slot 3.
- Key 17: Slot 3 is occupied, so it is inserted at slot 4.
- Key 11: Slot 4 is occupied, so it is inserted at slot 5.
- Key 24: Slots 3, 4, and 5 are occupied, so it is inserted at slot 6.

After the four insertions:

```
Slot:  0      1      2      3    4    5    6
Key:   Empty  Empty  Empty  10   17   11   24
```

After deleting key 17:

```
Slot:  0      1      2      3    4        5    6
Key:   Empty  Empty  Empty  10   Deleted  11   24
```

Looking up key 24:

```
3 -> 4 (Deleted) -> 5 -> 6 (Found)
```

The lookup continues through slot 4 because a tombstone means that the slot was previously occupied. If slot 4 were marked as empty instead, the search would stop there and incorrectly report that key 24 was missing.

### 4. Compute the load factor after the four original insertions using alpha = entries / buckets. State the expected cost of put/find/erase with a well-distributed hash and controlled load factor, and the worst case when keys all collide. Explain how that applies to this fixed-capacity table as more entries are added. Include time bounds for size and bucketCount and O(n + m) table space, with n entries and m buckets.

The load factor after the four original insertions is:

```
alpha = n / m
      = 4 / 7
      = approximately 0.57
```

With a well-distributed hash, the expected number of entries searched in a bucket depends on the load factor. A bucket search takes expected O(1 + alpha) time. If the load factor is kept under control, `put`, `find`, and `erase` take expected O(1) time. For insertion, this is an amortized bound since the vector may sometimes need more space.

In the worst case, all keys may end up in the same bucket. The program may then need to go through all n entries, making `put`, `find`, and `erase` take O(n) time.

In my implementation, the number of buckets stays fixed. As more entries are added, the load factor increases and the chains can become longer. This means the operations can become slower as the dictionary grows.

Both `size()` and `bucketCount()` take O(1) time because neither function needs to search through the entries.

The table uses O(n + m) space because it stores n entries across m buckets. For these bounds, I am assuming that comparing keys and working with individual values take constant time.

## AI Use

I used ChatGPT after completing and saving my initial design plan. I mainly used it to review my work and double-check the assignment requirements.

I wrote `RoomDictionary.cpp`, `main.cpp`, and `tests/student_tests.cpp` myself and used ChatGPT to review the code, check the dictionary logic, and verify the expected values, entry counts, and test results.

One useful suggestion I used was improving the key 0 test in `tests/student_tests.cpp`. Instead of only checking whether the insertion returned true, I also checked whether the correct value could be retrieved and whether the entry count increased.

For the dictionary implementation, I reused the separate chaining logic from the classroom demonstration in `CIS277-Dictionary-Demo.cpp`. I adapted the logic to support different bucket counts, the required return values, and a separate entry counter. I also kept the use of `std::erase_if` for deleting entries from a bucket.

One design choice was to keep a separate entry counter so that `size()` could return the number of stored entries without going through every bucket. The counter changes only when a new key is inserted or an existing key is removed.

One test that helped check this decision was updating key 17 from Tutoring to Math Center. The operation returned false, the stored value changed, and the entry count remained 4. Deleting key 17 reduced the count to 3, while attempting to delete it again left the count unchanged.

I verified the project by compiling with the required warning flags, running the demonstration, running my student tests, and running the supplied public validator. All demonstration cases, 24 student checks, and 94 public checks passed.

This assignment helped me better understand how separate chaining handles collisions and repeated keys. For example, when looking up key 31, the program checks bucket 3 but does not find a matching key, even though other entries are stored in that bucket. This helped me understand why the actual keys must be compared instead of just relying on their bucket positions. I also learned how longer chains can affect the performance of a hash table.
