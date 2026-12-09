#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <set>
#include <span>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>

#include "../common.hpp"

using NodeId = std::string;

const std::string kShovel{"Shovel"};

struct Point
{
    std::int64_t x{0};
    std::int64_t y{0};

    constexpr auto operator<=>(const Point& other) const noexcept = default;
    constexpr auto operator/(std::int64_t value) const noexcept { return Point{.x = x / value, .y = y / value}; }
    constexpr auto operator*(std::int64_t value) const noexcept { return Point{.x = x * value, .y = y * value}; }
};

constexpr auto operator+(const Point& lhs, const Point& rhs) noexcept
{
    return Point{rhs.x + lhs.x, rhs.y + lhs.y};
};

constexpr auto operator-(const Point& lhs, const Point& rhs) noexcept
{
    return Point{lhs.x - rhs.x, lhs.y - rhs.y};
};

struct PointDelta
{
    Point delta;
    NodeId origin;
    constexpr auto operator<=>(const PointDelta& other) const noexcept = default;
};

struct PointBetween
{
    NodeId lhs;
    NodeId rhs;
    constexpr auto operator<=>(const PointBetween& other) const noexcept = default;
};

struct Node
{
    NodeId id;
    std::variant<Point, PointDelta, PointBetween> location;

    constexpr auto operator<=>(const Node& other) const noexcept = default;
};

using Nodes = std::vector<Node>;

constexpr auto parse_id(std::string_view& input) noexcept -> NodeId
{
    if (input.starts_with("SHOVEL")) {
        input = input.substr(6);
        return kShovel;
    }
    std::size_t index{1};
    for (; index < input.size(); ++index) {
        if (input[index] == ' ') break;
    }
    NodeId id{input.substr(0, index)};
    input = input.substr(index);  // Remove id
    return id;
}

constexpr auto parse_number(std::string_view input) noexcept -> std::pair<std::int64_t, std::int64_t>
{
    std::size_t count{0};
    if (input[0] == '+') {
        input = input.substr(1);
        ++count;
    }
    std::size_t index{1};
    ++count;
    if (!std::isdigit(input[0]) && input[0] != '-') {
        return std::make_pair(1, 0);
    }
    for (; index < input.size(); ++index, ++count) {
        if (!is_digit(input[index])) break;
    }
    return std::make_pair(count, from_chars(input.substr(0, index)));
}

constexpr auto parse_line(std::string_view input) noexcept -> Node
{
    auto node_id = parse_id(input);
    input = input.substr(1);

    if (input.starts_with("is at ")) {
        input = input.substr(6);
        auto [count_x, x] = parse_number(input);
        input = input.substr(count_x + 1);
        auto [_, y] = parse_number(input);
        return {.id = node_id, .location = Point{x, y}};
    }
    if (input.starts_with("is between ")) {
        input = input.substr(11);
        auto lhs_id = parse_id(input);
        assert(input.starts_with(" and "));
        input = input.substr(5);
        auto rhs_id = parse_id(input);
        return {.id = node_id, .location = PointBetween{.lhs = lhs_id, .rhs = rhs_id}};
    }
    if (input.starts_with("is ")) {
        input = input.substr(3);
        auto [count_x, x] = parse_number(input);
        input = input.substr(count_x + 1);
        auto [count_y, y] = parse_number(input);
        input = input.substr(count_y + 1);
        assert(input.starts_with("from "));
        input = input.substr(5);
        auto origin_id = parse_id(input);
        return {.id = node_id, .location = PointDelta{.delta = {x, y}, .origin = origin_id}};
    }
    assert(false);
    return {};
}

template<typename T>
class Matrix
{
public:
    Matrix() = default;
    Matrix(std::size_t rows, std::size_t cols) noexcept : rows{rows}, cols{cols}, data_(rows * cols) {}
    Matrix(std::size_t rows, std::size_t cols, T value) noexcept : rows{rows}, cols{cols}, data_(rows * cols, value) {}

    auto operator()(std::size_t r, std::size_t c) noexcept -> T& { return data_[r * cols + c]; }
    auto operator[](std::size_t r, std::size_t c) noexcept -> T& { return data_[r * cols + c]; }

    auto operator[](std::size_t r) noexcept { return std::span{data_}.subspan(r * cols, cols); }
    auto operator[](std::size_t r) const noexcept { return std::span<const T>{data_}.subspan(r * cols, cols); }

    auto operator()(std::size_t r, std::size_t c) const noexcept -> const T& { return data_[r * cols + c]; }
    auto operator[](std::size_t r, std::size_t c) const noexcept -> const T& { return data_[r * cols + c]; }

    void swapRows(std::size_t lhs, std::size_t rhs)
    {
        if (lhs == rhs) return;
        for (std::size_t c = 0; c < cols; ++c) {
            std::swap(operator()(lhs, c), operator()(rhs, c));
        }
    }

public:
    std::size_t rows{0};
    std::size_t cols{0};

private:
    std::vector<T> data_;
};

template<typename T>
void print(Matrix<T> matrix) noexcept
{
    for (std::size_t r = 0; r < matrix.rows; ++r) {
        std::print("{::4}\n", matrix[r]);
    }
    std::print("\n");
}

// Gauss-Jordan Method
template<typename T>
void row_echelon_form(Matrix<T>& matrix) noexcept
{
    auto find_non_zero_row = [&matrix](std::size_t from_row, std::size_t col) {
        for (std::size_t r = from_row; r < matrix.rows; ++r) {
            if (matrix[r, col] != T{0}) return r;
        }
        return matrix.rows;
    };

    std::size_t pivot_col{0};

    for (std::size_t r = 0; r < matrix.rows && pivot_col < matrix.cols;) {
        auto pivot = find_non_zero_row(r, pivot_col);
        if (pivot == matrix.rows) {
            ++pivot_col;
            continue;
        }

        matrix.swapRows(r, pivot);
        auto pivot_elem = matrix[r, pivot_col];
        auto pivot_row = matrix[r];
        std::ranges::transform(pivot_row, pivot_row.begin(), [&](const auto& elem) { return elem / pivot_elem; });
        for (std::size_t rr = r + 1; rr < matrix.rows; ++rr) {
            auto target_row = matrix[rr];
            std::ranges::transform(
                pivot_row,
                target_row,
                target_row.begin(),
                [factor = target_row[pivot_col]](const auto& pivot, const auto& target) {
                    return target - pivot * factor;
                });
        }
        ++r;
        ++pivot_col;
    }
}

template<typename T>
auto solve_matrix_system(Matrix<T> matrix) noexcept
{
    std::unordered_map<std::int64_t, T> solution;

    auto lc = static_cast<int64_t>(matrix.cols - 1);

    for (std::size_t r = matrix.rows - 1; r > 0; --r) {
        auto row = matrix[r];
        auto col = std::distance(row.begin(), std::ranges::find(row, 1));

        if (col >= lc) continue;

        auto solved_variables_sum = [&]() -> std::optional<T> {
            T sum{0};
            for (std::size_t c = col + 1; c < matrix.cols - 1; ++c) {
                auto factor = matrix[r, c];
                if (factor == 0) continue;
                auto found_solution = solution.find(c);
                if (found_solution == solution.end()) return {};
                sum += solution[c] * matrix[r, c];
            }
            return sum;
        }();
        if (!solved_variables_sum.has_value()) continue;
        solution[col] = row[lc] - solved_variables_sum.value();
    }
    return solution;
}

constexpr auto solve(std::string_view input) noexcept -> std::string
{
    Nodes instructions;
    parse_input(input, [&](auto line) { instructions.push_back(parse_line(line)); });

    std::set<NodeId> ids;

    for (auto& node : instructions) {
        ids.insert(node.id);
        if (const auto* delta = std::get_if<PointDelta>(&node.location)) {
            ids.insert(delta->origin);
        }
        if (const auto* between = std::get_if<PointBetween>(&node.location)) {
            ids.insert(between->lhs);
            ids.insert(between->rhs);
        }
    }

    auto variable_count = ids.size();

    Matrix<double> matrix_x{instructions.size(), variable_count + 1, 0.0};
    Matrix<double> matrix_y{instructions.size(), variable_count + 1, 0.0};

    auto variable_index = [&ids](auto id) { return std::distance(ids.begin(), ids.find(id)); };

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        const auto& inst = instructions[i];
        if (const auto* point = std::get_if<Point>(&inst.location)) {
            matrix_x[i, variable_index(inst.id)] = 1;
            matrix_y[i, variable_index(inst.id)] = 1;

            matrix_x[i, variable_count] = point->x;
            matrix_y[i, variable_count] = point->y;
        }
        if (const auto* delta = std::get_if<PointDelta>(&inst.location)) {
            matrix_x[i, variable_index(inst.id)] = 1;
            matrix_y[i, variable_index(inst.id)] = 1;

            matrix_x[i, variable_index(delta->origin)] = -1;
            matrix_y[i, variable_index(delta->origin)] = -1;

            matrix_x[i, variable_count] = delta->delta.x;
            matrix_y[i, variable_count] = delta->delta.y;
        }
        if (const auto* between = std::get_if<PointBetween>(&inst.location)) {
            matrix_x[i, variable_index(inst.id)] = 1;
            matrix_y[i, variable_index(inst.id)] = 1;

            matrix_x[i, variable_index(between->lhs)] = -0.5;
            matrix_y[i, variable_index(between->lhs)] = -0.5;

            matrix_x[i, variable_index(between->rhs)] = -0.5;
            matrix_y[i, variable_index(between->rhs)] = -0.5;
        }
    }

    row_echelon_form(matrix_x);
    row_echelon_form(matrix_y);

    auto solve_x = solve_matrix_system(matrix_x);
    auto solve_y = solve_matrix_system(matrix_y);

    return std::format("{},{}", solve_x[variable_index("X")], solve_y[variable_index("X")]);
}

constexpr std::string_view kExample{
    "A is at 10606,13707\n"
    "B is +17,-161 from A\n"
    "C is -91,+60 from D\n"
    "E is at 10379,13888\n"
    "G is +0,-0 from H\n"
    "SHOVEL is between F and C\n"
    "F is at 9960,13817\n"
    "D is between E and B\n"};

int main(int argc, char* argv[])
{
    run_solution(argc, argv, kExample, solve);
}
