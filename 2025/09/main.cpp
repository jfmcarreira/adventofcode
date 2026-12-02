#include <algorithm>
#include <cassert>
#include <functional>
#include <ranges>
#include <string_view>
#include <utility>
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

using Map = std::vector<std::vector<std::int64_t>>;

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

constexpr auto is_valid(const Map& map, const Coord& p1, const Coord& p2) noexcept
{
    if (map[p1.y][p2.x] == 0) return false;
    if (map[p1.x][p2.y] == 0) return false;
    return true;
}

template<bool is_line>
constexpr void fill_line(std::int64_t line_index, std::int64_t p1, std::int64_t p2, Map& map) noexcept
{
    if (p1 > p2) {
        std::swap(p1, p2);
    }
    for (std::int64_t i = p1; i < p2; ++i) {
        if constexpr (is_line) {
            assert(line_index < map.size());
            assert(i < map[line_index].size());
            map[line_index][i] = 1;
        } else {
            assert(i < map.size());
            assert(line_index < map[i].size());
            map[i][line_index] = 1;
        }
    }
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

    auto y_order_points = points;
    std::ranges::sort(points, {}, &Coord::x);
    std::ranges::sort(y_order_points, {}, &Coord::y);

    auto width = std::ranges::max(points | std::views::transform(&Coord::x)) + 1;
    auto height = std::ranges::max(points | std::views::transform(&Coord::y)) + 1;

    Map map;
    map.resize(height);
    for (auto& line : map) {
        line.resize(width);
        std::ranges::fill(line, 0);
    }

    for (const auto& p : points) {
        map[p.y][p.x] = 1;
    }

    for (std::int64_t i = 0; i < points.size(); ++i) {
        for (std::int64_t j = i + 1; j < points.size(); ++j) {
            if (points[i].x == points[j].x) {
                fill_line<true>(points[i].x, points[i].y, points[j].y, map);
            }
            if (points[i].y == points[j].y) {
                fill_line<false>(points[i].y, points[i].x, points[j].x, map);
            }
        }
    }

    std::int64_t max_area{0};
    for (std::int64_t i = 0; i < points.size(); ++i) {
        for (std::int64_t j = i + 1; j < points.size(); ++j) {
            if (!is_valid(map, points[i], points[j])) continue;
            auto area = compute_area(points[i], points[j]);
            max_area = std::max(max_area, area);
        }
    }

    return max_area;
}

int main(int argc, char* argv[])
{
    // static_assert(solve(kExampleInput) == 24);
    run_solution(argc, argv, kExampleInput, solve);
}
