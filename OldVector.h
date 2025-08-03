#include <iostream>
#include <cstddef>
#include <stdlib.h>
#include <stdexcept>

namespace james {

	template <typename T>
	class Vector {
	public:
		Vector() = default;
		// rule of 5
		~Vector() {
			free(buffer_);
		}
		Vector(const Vector& other) {
			size_ = other.size_;
			capacity_ = other.capacity_;
			T* temp = static_cast<T*>(malloc(capacity_ * sizeof(T)));
			// check if no space
			buffer_ = temp;
			memcpy(buffer_, other.buffer_);
		}
		Vector& operator=(const Vector& other) {
			size_ = other.size_;
			capacity_ = other.capacity_;
			T* temp = static_cast<T*>(malloc(capacity_ * sizeof(T)));
			// check if no space
			buffer_ = temp;
			memcpy(buffer_, other.buffer_);
			return *this;
		}
		Vector(Vector&& other) {
			buffer_ = std::move(other.buffer_);
			size_ = other.size_;
			capacity_ = other.capacity_;
			other.buffer_ = nullptr;
		}
		Vector& operator=(Vector&& other) {
			buffer_ = std::move(other.buffer_);
			size_ = other.size_;
			capacity_ = other.capacity_;
			other.buffer_ = nullptr;
			return *this;
		}
		void push_back(T element) {
			// Implement.
			buffer_[size_++] = element;
			if (size_ == capacity_) {
				T* temp = static_cast<T*>(realloc(buffer_, 3 * capacity_ * sizeof(T)));
				// check if no space
				buffer_ = temp;
				capacity_ *= 3;
			}
		}
		const T& at(std::size_t index) const {
			// Implement.
			if (index < 0 || index >= size_) {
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
			T* temp = static_cast<T*>(realloc(buffer_, size_ * sizeof(T)));
			buffer_ = temp;
			capacity_ = size_;
		}
		void pop_back() {
			// Implement
			--size_;
		}
	private:
		// Data
		T* buffer_ = static_cast<T*>(malloc(sizeof(T)));
		size_t size_ = 0;
		size_t capacity_ = 1;
	};

} // namespace james
	