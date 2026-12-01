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
