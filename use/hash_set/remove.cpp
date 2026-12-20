#include <vector>
#include <list>
#include <functional>
#include <cassert>
#include <cstddef>

template <typename T, typename Hash = std::hash<T>>
class HashSet {
private:
    using Bucket = std::list<T>;
    std::vector<Bucket> table;
    Hash hasher;
    std::size_t num_buckets;

    std::size_t getBucketIndex(const T& element) const {
        return hasher(element) % num_buckets;
    }

public:
    explicit HashSet(std::size_t initial_buckets = 101)
        : table(initial_buckets == 0 ? 1 : initial_buckets),
          num_buckets(table.size()) {}

    bool contains(const T& element) const {
        std::size_t index = getBucketIndex(element);
        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if (*it == element) {
                return true;
            }
        }
        return false;
    }

    void insert(const T& element) {
        if (contains(element)) {
            return;
        }
        std::size_t index = getBucketIndex(element);
        table[index].push_back(element);
    }

    void remove(const T& element) {
        std::size_t index = getBucketIndex(element);
        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if (*it == element) {
                table[index].erase(it);
                return;
            }
        }
    }
};

void test() {
    HashSet<int> s;

    s.insert(10);
    s.insert(20);
    s.insert(30);

    s.remove(10);

    assert(!s.contains(10));
    assert(s.contains(20));
    assert(s.contains(30));

    s.remove(20);
    assert(!s.contains(20));

    s.remove(40);

    s.remove(30);
    assert(!s.contains(30));
}

int main() {
    test();
    return 0;
}