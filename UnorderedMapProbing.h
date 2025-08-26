#include <vector>
#include <utility>
#include <functional>

namespace james {

template<typename K, typename V, typename Hash = std::hash<K>>
class UnorderedMapProbing {
private:
	enum class Status : uint8_t {
		Empty, Deleted, Occupied
	};
	struct Slot {
		K key;
		V val;
		Status status = Status::Empty;
	};

public:
	explicit UnorderedMapProbing(int capacity = 1, const Hash& hasher = Hash{}) :
		slots_{std::vector<Slot>(capacity)},
		hasher_{hasher} {}

	bool contains(const K& key) const {
		size_t idx = hasher_(key) % slots_.size();
		while (slots_[idx].status != Status::Empty) {
			if (slots_[idx].status == Status::Occupied && slots_[idx].key == key) {
				return true;
			}
			idx = (idx + 1) % slots_.size();
		}
		return false;
	}

	V& operator[](const K& key) {
		if (contains(key)) {
			size_t idx = hasher_(key) % slots_.size();
			while (slots_[idx].status != Status::Empty) {
				if (slots_[idx].status == Status::Occupied && slots_[idx].key == key) {
					return slots_[idx].val;
				}
				idx = (idx + 1) % slots_.size();
			}
			__builtin_unreachable();
		}
		size_t idx = hasher_(key) % slots_.size(), first_deleted_idx = -1;
		while (slots_[idx].status != Status::Empty) {
			if (slots_[idx].status == Status::Deleted && first_deleted_idx == -1) {
				first_deleted_idx = idx;
			}
			idx = (idx + 1) % slots_.size();
		}
		if (first_deleted_idx != -1) {
			size_++;
			slots_[first_deleted_idx].key = key;
			slots_[first_deleted_idx].status = Status::Occupied;
			return slots_[first_deleted_idx].val = V();
		}
		slots_[idx].key = key;
		slots_[idx].status = Status::Occupied;
		return slots_[idx].val = V();
	}

	size_t erase(const K& key) {
		size_t idx = hasher_(key) % slots_.size();
		while (slots_[idx].status != Status::Empty) {
			if (slots_[idx].status == Status::Occupied && slots_[idx].key == key) {
				size_--;
				slots_[idx].status = Status::Deleted;
				return 1;
			}
			idx = (idx + 1) % slots_.size();
		}
		return 0; // nothing erased
	}

private:
	Hash hasher_;
	std::vector<Slot> slots_;
	size_t size_ = 0;
};

} // namespace james