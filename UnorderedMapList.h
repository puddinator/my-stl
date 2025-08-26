#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
#include <functional>

namespace james {

// uses external chaining (buckets)
template <typename K, typename V, typename H = std::hash<K>>
class UnorderedMapList {
private:
	struct Node {
		K key;
		V val;
		Node* next = nullptr;
	};
public:
	// explicit, or else this is allowed UnorderedMap<std::string, int> m = 5;
	explicit UnorderedMapList(size_t noOfBuckets = 10, const H& hasher = H()) :
		noOfBuckets_{std::max<size_t>(1, noOfBuckets)},
		buckets_{std::vector<Node*>(noOfBuckets_, nullptr)},
		hasher_(hasher) {}

	bool contains(const K& key) const {
		for (Node* cur = buckets_[hasher_(key) % noOfBuckets_]; cur != nullptr; cur = cur->next) {
			if (cur->key == key) {
				return true;
			}
		}
		return false;
	}

	V& operator[](const K& key) {
		Node*& front = buckets_[hasher_(key) % noOfBuckets_];
		for (Node* cur = front; cur != nullptr; cur = cur->next) {
			if (cur->key == key) {
				return cur->val;
			}
		}
		Node* newNode = new Node{key, V(), front};
		front = newNode;
		return front->val;
	}

	template <typename... Args>
	std::pair<V&, bool> try_emplace(const K& key, Args&&... ctorArgs) {
		if (contains(key)) {
			return {(*this)[key], false};
		}
		else {

		}
	}
private:
	size_t noOfBuckets_;
	std::vector<Node*> buckets_; // linked list
	H hasher_;
};

} // namespace james