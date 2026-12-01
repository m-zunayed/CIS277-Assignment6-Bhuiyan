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
