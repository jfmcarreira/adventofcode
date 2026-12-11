#ifndef _CONSTEXPR_QUEUE_HPP_
#define _CONSTEXPR_QUEUE_HPP_

#include <cassert>
#include <vector>

template<typename T>
class constexpr_queue
{
public:
    constexpr auto reserve(std::size_t size) const noexcept { return data_.reserve(size); }
    constexpr auto empty() const noexcept { return data_.empty(); }
    constexpr auto size() const noexcept { return data_.size(); }
    constexpr auto front() -> T&
    {
        assert(!data_.empty());
        return data_.front();
    }
    constexpr void push(T value) { data_.push_back(std::move(value)); }
    constexpr void pop() noexcept { data_.erase(data_.begin()); }

private:
    std::vector<T> data_;
};

#endif
