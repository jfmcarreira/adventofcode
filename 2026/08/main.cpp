#include <ranges>
#include <string>

#include "../common.hpp"

auto parse_line(std::string_view& input) noexcept -> std::string_view
{
    auto line_break_pos = input.find('\n');
    auto line = input.substr(0, line_break_pos);
    input = input.substr(line_break_pos + 1);
    return line;
}

constexpr auto solve(std::string_view input) noexcept -> std::string
{
    std::string seed{parse_line(input).substr(6)};
    auto start = from_chars(parse_line(input).substr(16));
    auto length = from_chars(parse_line(input).substr(17));

    std::int64_t step{0};
    while (std::ssize(seed) < start + length + 1) {
        seed += std::string_view{seed}.substr(step, step + 1) | std::views::reverse | std::ranges::to<std::string>();
        ++step;
    }

    return seed.substr(start - 1, length);
}

constexpr std::string_view kExample{
    "Seed: abcde\n"
    "Password start: 60\n"
    "Password length: 8\n"};

int main(int argc, char* argv[])
{
    run_solution(argc, argv, kExample, solve);
}
