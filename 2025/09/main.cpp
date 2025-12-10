#include <algorithm>
#include <cassert>
#include <string_view>
#include <vector>

#include "../common.hpp"

constexpr std::string_view kExampleInput{
    "7,1\n"
    "11,1\n"
    "11,7\n"
    "9,7\n"
    "9,5\n"
    "2,5\n"
    "2,3\n"
    "7,3"};

struct Coord
{
    std::int64_t x;
    std::int64_t y;
};

constexpr auto cabs(std::int64_t num) noexcept
{
    return num >= 0 ? num : -num;
}

constexpr auto compute_area(const Coord& p1, const Coord& p2) noexcept
{
    return (1 + cabs(p2.x - p1.x)) * (1 + cabs(p2.y - p1.y));
}

constexpr auto solve(std::string_view input) noexcept -> std::int64_t
{
    std::vector<Coord> points;
    parse_input(input, [&](auto line) {
        auto comma_index = line.find(',');
        points.push_back({
            .x = from_chars(line.substr(0, comma_index)),
            .y = from_chars(line.substr(comma_index + 1)),
        });
    });

    std::int64_t max_area{0};
    for (std::int64_t i = 0; i < points.size(); ++i) {
        for (std::int64_t j = i + 1; j < points.size(); ++j) {
            auto area = compute_area(points[i], points[j]);
            max_area = std::max(max_area, area);
        }
    }

    return max_area;
}

int main(int argc, char* argv[])
{
    static_assert(solve(kExampleInput) == 50);
    run_solution(argc, argv, kExampleInput, solve);
}
