#ifndef _MATRIX_HPP_
#define _MATRIX_HPP_

#include <cassert>
#include <span>
#include <vector>

template<typename T>
class Matrix
{
public:
    constexpr Matrix() = default;
    constexpr Matrix(std::size_t rows, std::size_t cols) noexcept : rows{rows}, cols{cols}, data_(rows * cols) {}
    constexpr Matrix(std::size_t rows, std::size_t cols, T value) noexcept :
        rows{rows}, cols{cols}, data_(rows * cols, value)
    {}
    constexpr ~Matrix() noexcept = default;
    constexpr Matrix(const Matrix&) = default;
    constexpr Matrix(Matrix&&) noexcept = default;
    constexpr auto operator=(const Matrix&) -> Matrix& = default;
    constexpr auto operator=(Matrix&&) noexcept -> Matrix& = default;

    constexpr auto operator()(std::size_t r, std::size_t c) noexcept -> T& { return data_[r * cols + c]; }
    constexpr auto operator[](std::size_t r, std::size_t c) noexcept -> T& { return data_[r * cols + c]; }

    constexpr auto operator[](std::size_t r) noexcept { return std::span{data_}.subspan(r * cols, cols); }
    constexpr auto operator[](std::size_t r) const noexcept
    {
        return std::span<const T>{data_}.subspan(r * cols, cols);
    }

    constexpr auto operator()(std::size_t r, std::size_t c) const noexcept -> const T& { return data_[r * cols + c]; }
    constexpr auto operator[](std::size_t r, std::size_t c) const noexcept -> const T& { return data_[r * cols + c]; }

    constexpr void swapRows(std::size_t lhs, std::size_t rhs)
    {
        if (lhs == rhs) return;
        for (std::size_t c = 0; c < cols; ++c) {
            std::swap(operator()(lhs, c), operator()(rhs, c));
        }
    }

    constexpr void push_row(std::vector<T>&& row) noexcept
    {
        if (cols == 0) {
            cols = row.size();
        }
        assert(row.size() == cols);
        data_.append_range(row);
        ++rows;
    }

    constexpr auto count() const noexcept { return data_.size(); }
    constexpr auto srows() const noexcept { return static_cast<std::int64_t>(rows); }
    constexpr auto scols() const noexcept { return static_cast<std::int64_t>(cols); }
    constexpr void clear() noexcept
    {
        cols = 0;
        rows = 0;
        data_.clear();
    }

    [[nodiscard]] constexpr auto begin() noexcept { return data_.begin(); }
    [[nodiscard]] constexpr auto begin() const noexcept { return data_.begin(); }
    [[nodiscard]] constexpr auto end() noexcept { return data_.end(); }
    [[nodiscard]] constexpr auto end() const noexcept { return data_.end(); }
    [[nodiscard]] constexpr auto cbegin() const noexcept { return data_.cbegin(); }
    [[nodiscard]] constexpr auto cend() const noexcept { return data_.cend(); }

public:
    std::size_t rows{0};
    std::size_t cols{0};

private:
    std::vector<T> data_;
};

#endif
