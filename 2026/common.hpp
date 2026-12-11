#ifndef _COMMON_HPP_
#define _COMMON_HPP_

#include <algorithm>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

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

constexpr auto from_chars(std::string_view input) noexcept -> std::int64_t
{
    std::int64_t value{0};
    [[maybe_unused]] auto [p, ec] = std::from_chars(input.begin(), input.end(), value);  // NOLINT
    return value;
}

constexpr auto to_chars(std::int64_t number, int base = 10) -> std::string
{
    std::array<char, std::numeric_limits<std::int64_t>::digits + 2> buffer{};
    auto [p, ec] = std::to_chars(buffer.begin(), buffer.end(), number, base);
    return std::string{buffer.data(), p};
}

constexpr auto is_digit(char c) noexcept -> bool
{
    return c >= '0' && c <= '9';
}

template<typename T>
constexpr auto remove_duplicates(std::vector<T>& list) noexcept
{
    std::ranges::sort(list, std::less<>{});
    list.erase(std::unique(list.begin(), list.end()), list.end());
}

template<typename F>
auto parse_file(const std::filesystem::path& file_name, F&& parsing) noexcept
{
    std::ifstream input_file(file_name, std::ios_base::in);
    std::string line;
    while (std::getline(input_file, line)) {
        parsing(line);
    }
}

template<typename F>
constexpr auto parse_input(std::string_view input, char delimiter, F&& parsing) noexcept
{
    while (!input.empty()) {
        auto line_break_pos = input.find(delimiter);
        parsing(input.substr(0, line_break_pos));
        if (line_break_pos == std::string_view::npos) break;
        input = input.substr(line_break_pos + 1);
    }
}

template<typename F>
constexpr auto parse_input(std::string_view input, F&& parsing) noexcept
{
    parse_input(input, '\n', std::forward<F>(parsing));
}

template<typename T, typename F = std::identity>
constexpr void print_elements(const T& elements, F&& format = {})
{
    if !consteval {
        for (const auto& elem : elements) {
            std::cout << format(elem) << "\n";
        }
        std::cout << std::endl;
    }
}

constexpr auto lines_to_rows(std::string_view input) noexcept
{
    std::vector<std::string> rows;
    while (!input.empty()) {
        auto line_break_pos = input.find('\n');
        auto line = input.substr(0, line_break_pos);
        rows.push_back(std::string{line});
        if (line_break_pos == std::string_view::npos) break;
        input = input.substr(line_break_pos + 1);
    }
    return rows;
}

template<typename F>
constexpr auto run_solution(int argc, char* argv[], std::string_view example_input, F&& solve) noexcept
{
    if (argc < 2) {
        std::cout << "Missing input!" << std::endl;
        return 1;
    }

    auto run = [&](auto&& input) { std::print("{}\n", solve(input)); };

    std::string filename{argv[1]};
    if (filename == "inline_example" || filename == "inline") {
        run(example_input);
        return 0;
    }
    std::error_code ec;
    if (!std::filesystem::exists(filename, ec)) return 1;
    std::ifstream file(argv[1]);
    run(std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>()));
    return 0;
}

template<typename F1, typename F2>
constexpr auto
run_solution(int argc, char* argv[], std::string_view example_input, F1&& solve_part1, F2&& solve_part2) noexcept
{
    return run_solution(argc, argv, example_input, [&](auto input) {
        return std::format("Part1: {}\nPart2: {}\n", solve_part1(input), solve_part2(input));
    });
}

#endif
