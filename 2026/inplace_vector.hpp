#ifndef _INPLACE_VECTOR_HPP_
#define _INPLACE_VECTOR_HPP_

#include <array>
#include <cassert>
#include <utility>

template<typename T, std::size_t Capacity>
class inplace_vector
{
public:
    using value_type = T;

    constexpr auto size() const noexcept { return size_; }
    constexpr auto capacity() const noexcept { return Capacity; }
    constexpr auto empty() const noexcept { return size_ == 0; }

    constexpr auto begin() noexcept { return data_.begin(); }
    constexpr auto end() noexcept { return begin() + size_; }

    constexpr auto begin() const noexcept { return data_.begin(); }
    constexpr auto end() const noexcept { return begin() + size_; }

    constexpr auto& operator[](std::size_t i) noexcept { return data_[i]; }
    constexpr const auto& operator[](std::size_t i) const noexcept { return data_[i]; }

    constexpr auto& front() noexcept { return data_.front(); }
    constexpr const auto& front() const noexcept { return data_.front(); }

    constexpr void push_back(T&& value) noexcept
    {
        assert(size_ < Capacity);
        data_[size_] = std::move(value);
        ++size_;
    }

    constexpr void push_back(T value) noexcept
    {
        assert(size_ < Capacity);
        data_[size_] = std::move(value);
        ++size_;
    }

    constexpr void pop_back() noexcept
    {
        assert(!empty());
        --size_;
    }

private:
    std::array<T, Capacity> data_{};
    std::size_t size_{0};
};

#endif
