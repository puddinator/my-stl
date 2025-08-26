#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
#include <functional>

namespace james {

// uses external chaining (buckets)
template <typename K, typename V, typename H = std::hash<K>>
class UnorderedMap {
public:
	// explicit, or else this is allowed UnorderedMap<std::string, int> m = 5;
	explicit UnorderedMap(size_t noOfBuckets = 10, const H& hasher = H()) :
		noOfBuckets_{std::max<size_t>(1, noOfBuckets)},
		buckets_{std::vector<std::vector<std::pair<K, V>>>(noOfBuckets_, std::vector<std::pair<K, V>>())},
		hasher_(hasher) {}

	bool contains(const K& key) const {
		const auto& bucket = buckets_[hasher_(key) % noOfBuckets_];
		for (const auto& [k, v] : bucket) {
			if (k == key) {
				return true;
			}
		}
		return false;
	}

	V& operator[](const K& key) {
		auto& bucket = buckets_[hasher_(key) % noOfBuckets_];
		typename std::vector<std::pair<K, V>>::iterator matchingIt = bucket.end();
		for (auto it = bucket.begin(); it != bucket.end(); ++it) {
			if (it->first == key) {
				matchingIt = it;
				break;
			}
		}

		if (matchingIt == bucket.end()) {
			// create default value
			bucket.emplace_back(key, V());
			return bucket.back().second;
		} else {
			return matchingIt->second;
		}
	}

	size_t erase(const K& key) { // should return iterator

	}

	template <typename... Args>
	std::pair<V&, bool> try_emplace(const K& key, Args&&... ctorArgs) {
		if (contains(key)) {
			return {(*this)[key], false};
		}
		else {
			auto& bucket = buckets_[hasher_(key) % noOfBuckets_];
			bucket.emplace_back(key, ctorArgs...);
			return {bucket.back().second, true};
		}
	}
private:
	size_t noOfBuckets_;
	std::vector<std::vector<std::pair<K, V>>> buckets_;
	H hasher_;
};

} // namespace james