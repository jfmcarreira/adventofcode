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
    auto barcodes = lines_to_rows(input);
    auto instruction_size = std::views::transform(barcodes, [](const auto& elem) {
        auto space_pos = elem.find_first_of(' ');
        return solve_barcode(elem.substr(0, space_pos));
    });
    print_elements(instruction_size);

    return std::ranges::fold_left(
        instruction_size, 0, [](const auto& result, const auto& elem) { return result + elem; });
}

constexpr std::string_view kExample{
    "rgbrgbrgbr\n"
    "?rv\n"
    "o??v???y\n"
    "??bg?v??\n"
    "??b?????\n"
    "???\n"};
static_assert(solve(kExample) == 16);

int main(int argc, char* argv[])
{
    run_solution(argc, argv, kExample, solve);
}
