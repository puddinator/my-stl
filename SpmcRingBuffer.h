#include <vector>
#include <optional>
#include <mutex>
#include <cstdint>
#include <stdexcept>

template <class T>
class SpmcRing {
public:
	struct ReadResult {
		std::optional<T> value;  // empty => nothing to read
		uint64_t dropped = 0;    // items this consumer missed since last pop()
	};

	SpmcRing(std::size_t capacity, std::size_t num_consumers)
		: buffer_(capacity),
		  capacity_(capacity),
		  head_seq_(num_consumers, 0),
		  tail_seq_(0) {
		if (capacity_ == 0) throw std::invalid_argument("capacity must be > 0");
		if (num_consumers == 0) throw std::invalid_argument("num_consumers must be > 0");
	}

	void push(T v) {
		std::lock_guard<std::mutex> lk(mu_);
		buffer_[static_cast<std::size_t>(tail_seq_ % capacity_)] = v;
		++tail_seq_;
	}

	ReadResult pop(std::size_t consumer_id) {
		std::lock_guard<std::mutex> lk(mu_);

		// Oldest sequence still present in the ring.
		const uint64_t min_allowed = (tail_seq_ > capacity_) ? (tail_seq_ - capacity_) : 0;

		uint64_t dropped = 0;
		if (head_seq_[consumer_id] < min_allowed) {
			dropped = min_allowed - head_seq_[consumer_id];   // everything before min_allowed was overwritten
			head_seq_[consumer_id] = min_allowed;
		}

		if (head_seq_[consumer_id] == tail_seq_) {
			// Nothing new to read (but we still report any dropped count)
			return {std::nullopt, dropped};
		}

		const std::size_t slot = static_cast<std::size_t>(head_seq_[consumer_id] % capacity_);
		T out = buffer_[slot];          // copy; change to std::move if appropriate for your T
		++head_seq_[consumer_id];
		return {std::move(out), dropped};
	}

	uint64_t total_produced() const {
		std::lock_guard<std::mutex> lk(mu_);
		return tail_seq_;
	}

	uint64_t consumer_position(std::size_t consumer_id) const {
		std::lock_guard<std::mutex> lk(mu_);
		check_consumer(consumer_id);
		return head_seq_[consumer_id];
	}

private:
	std::vector<T> buffer_;
	const std::size_t capacity_;

	// Monotonic sequence numbers (never modulo).
	std::vector<uint64_t> head_seq_;  // per-consumer "next to read"
	uint64_t tail_seq_;               // next slot to write

	mutable std::mutex mu_;
};
