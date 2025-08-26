// Write your solution here
// C++20 for C++, Python 3.13 for Python
#include <utility>
#include <stdexcept>

namespace getcracked
{
	template <typename T>
	struct custom_deleter
	{
		void operator()(T* pointer) const
		{
			delete pointer;
		}
	};

	template <typename T, typename D = custom_deleter<T>>
	class unique_ptr
	{
	public:
		unique_ptr() : pointer_{nullptr} { }
		unique_ptr(T* pointer) : pointer_{pointer} { }

		unique_ptr(const unique_ptr&) {
			throw std::invalid_argument("");
		};
		unique_ptr& operator=(const unique_ptr&) {
			throw std::invalid_argument("");
		};

		unique_ptr(unique_ptr&& other) noexcept {
			pointer_ = other.pointer_;
			other.pointer_ = nullptr;
		}
		unique_ptr& operator=(unique_ptr&& other) noexcept {
			if (this == &other) return *this;
			reset();
			pointer_ = other.pointer_;
			other.pointer_ = nullptr;
			return *this;
		}

		~unique_ptr() {
			D{}(pointer_);
		}

		T* release() {
			auto temp = pointer_;
			pointer_ = nullptr;
			return temp;
		}

		void reset(T* pointer) {
			D{}(pointer_);
			pointer_ = pointer;
		}

		bool is_owning() const {
			return pointer_ != nullptr;
		}


		T& operator*() const { return *pointer_; }
		T* operator->() const { return pointer_; }
		operator bool() const { return is_owning(); }

	private:
		T* pointer_;
	};
}