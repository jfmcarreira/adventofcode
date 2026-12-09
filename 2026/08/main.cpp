#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <string>

#include "../common.hpp"

template<typename F, typename T>
constexpr auto check_solution(F&& function, std::string_view input, T result) noexcept
{
    return function(input) == result;
}

constexpr auto parse_line(std::string_view& input) noexcept -> std::string_view
{
    auto line_break_pos = input.find('\n');
    auto line = input.substr(0, line_break_pos);
    input = input.substr(line_break_pos + 1);
    return line;
}

constexpr auto find_step_count(std::size_t seed_size, std::size_t target_size) noexcept
{
    std::size_t step{0};
    while (seed_size < target_size) {
        seed_size += step + 1;
        ++step;
    }
    return step;
}

constexpr auto solve_implementation(std::string_view input, std::int64_t offset) noexcept -> std::string
{
    std::string seed{parse_line(input).substr(6)};
    auto start = from_chars(parse_line(input).substr(16)) + offset;
    auto length = from_chars(parse_line(input).substr(17));

    auto total_step_count = find_step_count(seed.size(), start + length);
    auto allocated = total_step_count * 2;
    auto fill_step_count = find_step_count(seed.size(), allocated);

    std::size_t count = seed.size();

    std::size_t write_index = seed.size();
    seed.resize(allocated);

    std::size_t step{0};

    while (step < fill_step_count) {
        for (std::int64_t i = step + 1 - 1; i >= 0; --i) {
            auto copy_index = (step + i);
            auto to_copy = seed[copy_index % allocated];
            seed[write_index % allocated] = to_copy;
            ++write_index;
            ++count;
        }
        ++step;
    }

    std::string password;
    std::size_t password_write_index{0};
    password.resize(length);

    while (count + step + 1 < start) {
        count += step + 1;
        ++step;
    }

    std::size_t target_length = start + length - 1;
    while (count < target_length) {
        for (std::int64_t i = step + 1 - 1; i >= 0; --i) {
            auto to_copy = seed[(step + i) % allocated];
            password[password_write_index % length] = to_copy;
            ++count;
            ++password_write_index;
            if (count >= target_length) {
                break;
            }
        }

        ++step;
    }

    std::rotate(password.begin(), password.begin() + (password_write_index % length), password.end());
    return password;
}

constexpr auto solve(std::string_view input) noexcept -> std::string
{
    // return solve_implementation(input, 0);
    return solve_implementation(input, 100000000000000);
}

constexpr auto solve_part1(std::string_view input)
{
    return solve_implementation(input, 0);
}

constexpr std::string_view kExample{
    "Seed: abcde\n"
    "Password start: 60\n"
    "Password length: 8\n"};

static_assert(check_solution(solve_part1, kExample, std::string_view{"dceacbed"}));

int main(int argc, char* argv[])
{
    run_solution(argc, argv, kExample, solve);
}
