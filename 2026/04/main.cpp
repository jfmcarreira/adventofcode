#include <algorithm>
#include <ranges>
#include <string>

#include "../common.hpp"

constexpr char kAnyChar{'?'};

constexpr auto instruction_matches(std::string_view input, std::string instruction) noexcept -> bool
{
    for (std::size_t i = 0; i < input.size(); ++i) {
        auto& expected = instruction[i % instruction.size()];
        if (input[i] == kAnyChar) continue;
        if (input[i] == expected) continue;
        if (expected == kAnyChar) {
            expected = input[i];
            continue;
        }
        return false;
    }
    return true;
}

constexpr auto solve_barcode(std::string_view input) noexcept -> std::int64_t
{
    for (std::size_t i = 1; i < input.size(); ++i) {
        auto instruction = input.substr(0, i);
        if (instruction_matches(input, std::string{instruction})) {
            return i;
        }
    }
    return input.size();
}

constexpr auto solve(std::string_view input) noexcept -> std::int64_t
{
    std::string single_barcode{input};
    single_barcode.erase(std::remove(single_barcode.begin(), single_barcode.end(), '\n'), single_barcode.end());
    single_barcode.erase(std::remove(single_barcode.begin(), single_barcode.end(), ' '), single_barcode.end());
    return solve_barcode(single_barcode);
}

constexpr std::string_view kExample{
    "rro??\n"
    "?g\n"
    "?g???\n"
    "??r?????\n"
    "??g?\n"
    "??\n"
    "yy?v?o\n"
    "???v\n"
    "b?g??\n"
    "?y??v?or\n"
    "????r?o\n"
    "??\n"
    "?????\n"
    "?r??v?r\n"};
static_assert(solve(kExample) == 16);

int main(int argc, char* argv[])
{
    run_solution(argc, argv, kExample, solve);
}
