#include <vector>
#include <list>
#include <functional>
#include <cassert>

template <typename T, typename Hash = std::hash<T>>
class HashSet {
private:
    using Bucket = std::list<T>;
    std::vector<Bucket> table;
    Hash hasher;
    size_t num_buckets;

    size_t getBucketIndex(const T& element) const {
        return hasher(element) % num_buckets;
    }

public:
    explicit HashSet(size_t initial_buckets = 101)
        : table(initial_buckets == 0 ? 1 : initial_buckets),
          num_buckets(table.size()) {}

    bool contains(const T& element) const {
        size_t index = getBucketIndex(element);
        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if (*it == element) {
                return true;
            }
        }
        return false;
    }
};

void test() {
    HashSet<int> s;

    assert(!s.contains(5));
    assert(!s.contains(10));
    assert(!s.contains(20));
}

int main() {
    test();
    return 0;
}