# Lab 7: hash tables and the campus directory

A generic `HashTable<Key, Value>` with linear probing and a fixed number of buckets, used as a student directory keyed by student id. Each bucket is empty, occupied or deleted, and every search counts its probes.

- `insert`, `find`, `erase` (marks the bucket deleted) and `loadFactor`, with probe statistics for successful and unsuccessful searches.
- `insertRecycle` reuses deleted buckets without creating duplicate keys. It remembers the first deleted bucket it passes, keeps probing to make sure the key isn't already further along, and only then goes back to fill the deleted bucket.

## Results (`loadFactor.csv`)

| Table | Load factor | Avg probes, found | Avg probes, not found | Max found / not found |
|---|---|---|---|---|
| 2003 buckets | 0.50 | 1.47 | 2.48 | 12 / 21 |
| 1361 buckets | 0.73 | 2.23 | 6.11 | 35 / 40 |
| 1009 buckets | 0.99 | 17.51 | 241.16 | 535 / 609 |
| 2003 buckets, after 500 graduates were erased | 0.75 effective | 2.97 | 7.58 | 57 / 62 |
| 1361 buckets with `insertRecycle` | 0.88 effective | 3.25 | 17.90 | 63 / 107 |

Deleted buckets still count as taken for plain `insert`. In the 1361-bucket table, 500 graduates left 500 deleted buckets, so only 361 of the 500 new students fit and 139 inserts failed. With `insertRecycle` all 500 got in: 302 went into deleted buckets and 198 into empty ones, and all 1000 year-2 ids were found.

## Build and run
```
g++ -std=c++17 cmpe126-lab7.cpp studentRecord.cpp -o lab7
./lab7
```

`studentRecord.h`, `studentRecord.cpp` and the data files were provided by the course. All student data is randomly generated. I wrote the hash table and the experiments.
