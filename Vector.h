#include <cstddef>
#include <stdexcept>
#include <new>

namespace james {

template <typename T>
class Vector {
public:
	Vector() = default;
	// rule of 5
	~Vector() {
		for (size_t i = 0; i < size_; ++i) {
			std::destroy_at(buffer_ + i);
		}
		operator delete(buffer_);
	}
	Vector(const Vector& other) {
		size_ = other.size_;
		capacity_ = other.capacity_;
		buffer_ = static_cast<T*>(operator new(capacity_ * sizeof(T)));
		for (std::size_t i = 0; i < size_; ++i) {
			std::construct_at(buffer_ + i, other.buffer_[i]);
		}
	}
	Vector& operator=(const Vector& other) {
		if (this == &other) return *this;

		// destroy old
		for (std::size_t i = 0; i < size_; ++i)
			std::destroy_at(buffer_ + i);
		::operator delete(buffer_, capacity_ * sizeof(T));

		size_ = other.size_;
		capacity_ = other.capacity_;
		buffer_ = static_cast<T*>(operator new(capacity_ * sizeof(T)));
		for (std::size_t i = 0; i < size_; ++i) {
			std::construct_at(buffer_ + i, other.buffer_[i]);
		}
		return *this;
	}
	Vector(Vector&& other) noexcept {
		buffer_   = other.buffer_;
		size_     = other.size_;
		capacity_ = other.capacity_;

		other.buffer_ = nullptr;
		other.size_ = 0;
		other.capacity_ = 0;
	}
	Vector& operator=(Vector&& other) noexcept {
		if (this == &other) return *this;

		// destroy old
		for (std::size_t i = 0; i < size_; ++i)
			std::destroy_at(buffer_ + i);
		::operator delete(buffer_, capacity_ * sizeof(T));

		// steal other's state
		buffer_   = other.buffer_;
		size_     = other.size_;
		capacity_ = other.capacity_;

		other.buffer_ = nullptr;
		other.size_ = 0;
		other.capacity_ = 0;
		return *this;
	}

	template <typename U>
	requires (std::is_assignable_v<T&, U&&>)
	void push_back(U&& element) {
		// Implement.
		std::construct_at(buffer_ + size_++, element);
		if (size_ == capacity_) {
			T* newBuf = static_cast<T*>(operator new(capacity_ * 3 * sizeof(T)));
			for (std::size_t i = 0; i < size_; ++i) {
				std::construct_at(newBuf + i, std::move(buffer_[i]));
				std::destroy_at(buffer_ + i);
			}
			operator delete(buffer_);
			buffer_ = newBuf;
			capacity_ *= 3;
		}
	}
	const T& at(std::size_t index) const {
		// Implement.
		if (index >= size_) {
			throw std::out_of_range("");
		}
		return buffer_[index];
	}
	std::size_t getSize() const {
		// Implement.
		return size_;
	}
	std::size_t getCapacity() const {
		// Implement
		return capacity_;
	}
	void shrinkToFit() {
		// Implement
		if (size_ == capacity_) return;
		T* newBuf = static_cast<T*>(::operator new(size_ * sizeof(T)));
		for (std::size_t i = 0; i < size_; ++i) {
			std::construct_at(newBuf + i, std::move(buffer_[i]));
			std::destroy_at(buffer_ + i);
		}
		::operator delete(buffer_, capacity_ * sizeof(T));
		buffer_ = newBuf;
		capacity_ = size_;
	}
	void pop_back() {
		// Implement
		--size_;
	}
private:
	// Data
	T* buffer_ = static_cast<T*>(operator new(sizeof(T)));
	size_t size_ = 0;
	size_t capacity_ = 1;
};

} // namespace james
	