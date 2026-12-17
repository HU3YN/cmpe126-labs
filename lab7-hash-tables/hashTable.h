#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <cstddef>
#include <functional>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct HashStats {
    int successfulFinds = 0;
    int successfulProbes = 0;
    int unsuccessfulFinds = 0;
    int unsuccessfulProbes = 0;
    int maxSuccessfulProbes = 0;
    int maxUnsuccessfulProbes = 0;

    double avgSuccessfulProbes() const {
        if (successfulFinds == 0) {
            return 0.0;
        }
        double total = successfulProbes;
        return total / successfulFinds;
    }

    double avgUnsuccessfulProbes() const {
        if (unsuccessfulFinds == 0) {
            return 0.0;
        }
        double total = unsuccessfulProbes;
        return total / unsuccessfulFinds;
    }

    void reset() {
        successfulFinds = 0;
        successfulProbes = 0;
        unsuccessfulFinds = 0;
        unsuccessfulProbes = 0;
        maxSuccessfulProbes = 0;
        maxUnsuccessfulProbes = 0;
    }
};

const int EMPTY = 0;
const int OCCUPIED = 1;
const int DELETED = 2;

template <typename Key, typename Value>
class HashTable {
public:
    struct Bucket {
        Key key;
        Value value;
        int state = EMPTY;
    };

    HashTable(int capacity) {
        if (capacity <= 0) {
            throw std::invalid_argument("hash table capacity invalid");
        }
        buckets.resize(capacity);
    }

    bool insert(const Key& key, const Value& value) {
        int cap = capacity();
        std::size_t home = homeBucket(key);

        for (int i = 0; i < cap; i++) {
            int index = (home + i) % cap;

            if (buckets[index].state == EMPTY) {
                buckets[index].key = key;
                buckets[index].value = value;
                buckets[index].state = OCCUPIED;
                count = count + 1;
                return true;
            } else if (buckets[index].state == OCCUPIED) {
                if (buckets[index].key == key) {
                    buckets[index].value = value;
                    return true;
                }
            }
        }

        return false;
    }

    bool insertRecycle(const Key& key, const Value& value) {
        int cap = capacity();
        std::size_t home = homeBucket(key);
        int firstDeleted = -1;
        int firstEmpty = -1;
        for (int i = 0; i < cap; i++) {
            int index = (home + i) % cap;

            if (buckets[index].state == EMPTY) {
                firstEmpty = index;
                break;
            } else if (buckets[index].state == OCCUPIED) {
                if (buckets[index].key == key) {
                    buckets[index].value = value;
                    return true;
                }
            } else {
                if (firstDeleted == -1) {
                    firstDeleted = index;
                }
            }
        }

        int target = -1;
        if (firstDeleted != -1) {
            target = firstDeleted;
        } else {
            target = firstEmpty;
        }

        if (target == -1) {
            return false;
        }

        if (buckets[target].state == DELETED) {
            tombstoneCount = tombstoneCount - 1;
            recycledCount = recycledCount + 1;
        }

        buckets[target].key = key;
        buckets[target].value = value;
        buckets[target].state = OCCUPIED;
        count = count + 1;
        return true;
    }

    Value* find(const Key& key) {
        int probes = 0;
        int index = locate(key, probes);

        if (index != -1) {
            stats.successfulFinds = stats.successfulFinds + 1;
            stats.successfulProbes = stats.successfulProbes + probes;
            if (probes > stats.maxSuccessfulProbes) {
                stats.maxSuccessfulProbes = probes;
            }

            return &buckets[index].value;
        } else {
            stats.unsuccessfulFinds = stats.unsuccessfulFinds + 1;
            stats.unsuccessfulProbes = stats.unsuccessfulProbes + probes;
            if (probes > stats.maxUnsuccessfulProbes) {
                stats.maxUnsuccessfulProbes = probes;
            }

            return nullptr;
        }
    }

    bool erase(const Key& key) {
        int probes = 0;
        int index = locate(key, probes);

        if (index == -1) {
            return false;
        }
        buckets[index].state = DELETED;

        buckets[index].key = Key();
        buckets[index].value = Value();

        count = count - 1;
        tombstoneCount = tombstoneCount + 1;
        return true;
    }

    int size() const {
        return count;
    }

    int capacity() const {
        return buckets.size();
    }

    int tombstones() const {
        return tombstoneCount;
    }

    int recycledTombstones() const {
        return recycledCount;
    }

    double loadFactor() const {
        double records = count;
        return records / capacity();
    }

    double effectiveLoadFactor() const {
        double used = count + tombstoneCount;
        return used / capacity();
    }

    const HashStats& getStats() const {
        return stats;
    }

    std::string getHashStats() const {
        std::ostringstream out;
        out << std::fixed << std::setprecision(4);
        out << effectiveLoadFactor() << ",";
        out << capacity() << ",";
        out << size() << ",";
        out << stats.successfulFinds << ",";
        out << stats.avgSuccessfulProbes() << ",";
        out << stats.unsuccessfulFinds << ",";
        out << stats.avgUnsuccessfulProbes() << ",";
        out << stats.maxSuccessfulProbes << ",";
        out << stats.maxUnsuccessfulProbes;
        return out.str();
    }

    void resetHashStats() {
        stats.reset();
    }

private:
    std::vector<Bucket> buckets;
    int count = 0;
    int tombstoneCount = 0;
    int recycledCount = 0;
    HashStats stats;

    std::size_t homeBucket(const Key& key) const {
        std::hash<Key> hasher;
        std::size_t hashValue = hasher(key);
        return hashValue % buckets.size();
    }

    int locate(const Key& key, int& probes) const {
        int cap = capacity();
        std::size_t home = homeBucket(key);
        probes = 0;

        for (int i = 0; i < cap; i++) {
            int index = (home + i) % cap;
            probes = probes + 1;

            if (buckets[index].state == EMPTY) {
                return -1;
            } 
            else if (buckets[index].state == OCCUPIED) {
                if (buckets[index].key == key) {
                    return index;
                }
            }
        }

        return -1;
    }
};

#endif
