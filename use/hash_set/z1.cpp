#include <vector>
#include <list>
#include <functional>
#include <cstddef>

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
};

int main() {
    HashSet<int> s1;
    HashSet<int> s2(10);

    return 0;
}