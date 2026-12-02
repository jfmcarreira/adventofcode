#include <algorithm>
#include <functional>
#include <ranges>
#include <vector>

#include "../common.hpp"

constexpr std::string_view kExampleInput{
    "57\n"
    "57\n"
    "55\n"
    "57\n"
    "76\n"
    "78\n"
    "57\n"
    "45\n"
    "43\n"
    "78\n"
    "43\n"
    "76\n"
    "43\n"
    "78\n"
    "57\n"
    "45\n"
    "57\n"
    "76\n"
    "43\n"
    "43\n"
    "76"};

struct HistogramElement
{
    std::int64_t number{0};
    std::size_t count{0};
};

constexpr auto solve(std::string_view input) noexcept -> std::int64_t
{
    auto rows = lines_to_rows(input) | std::views::transform([](const auto& line) { return from_chars(line); }) |
                std::ranges::to<std::vector>();
    std::ranges::sort(rows);
    print_elements(rows);

    std::vector<HistogramElement> histogram;
    for (const auto& number : rows) {
        if (histogram.empty() || histogram.back().number != number) {
            histogram.push_back({.number = number, .count = 1});
            continue;
        }
        ++histogram.back().count;
    }

    std::ranges::sort(histogram, std::greater<>{}, &HistogramElement::count);
    print_elements(histogram, [](const auto& elem) { return std::format("{}: {}", elem.number, elem.count); });

    return std::ranges::fold_left(
        histogram | std::views::take(3), 1, [](const auto& result, const auto& elem) { return result * elem.number; });
}

int main(int argc, char* argv[])
{
    static_assert(solve(kExampleInput) == 186276);
    run_solution(argc, argv, kExampleInput, solve);
}
