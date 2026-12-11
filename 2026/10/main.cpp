#include <algorithm>
#include <array>
#include <functional>
#include <limits>
#include <map>
#include <ranges>
#include <string_view>

#include "../common.hpp"
#include "../constexpr_queue.hpp"
#include "../matrix.hpp"

constexpr char kRobot{'@'};
constexpr char kWall{'#'};
constexpr char kShelter{'S'};

using MapElem = char;
using Map = Matrix<MapElem>;

constexpr auto parse_input(std::string_view input) noexcept
{
    std::vector<Map> maps;
    Map map;

    while (!input.empty()) {
        auto line_break_pos = input.find('\n');
        if (line_break_pos > 0) {
            map.push_row(input.substr(0, line_break_pos) | std::ranges::to<std::vector>());
        } else {
            maps.push_back(map);
            map.clear();
        }
        if (line_break_pos == std::string_view::npos) break;
        input = input.substr(line_break_pos + 1);
    }
    maps.push_back(map);
    return maps;
}

template<typename Node, typename Neighbours, typename Predicate>
constexpr auto breadth_first_search(Node start, Neighbours&& retrieve_neighbours, Predicate&& stop_condition)
    -> std::optional<std::size_t>
{
    constexpr_queue<Node> pending_nodes;
    std::map<Node, std::size_t> visited_distance;
    pending_nodes.push(start);
    visited_distance[start] = 0;
    while (!pending_nodes.empty()) {
        auto current = pending_nodes.front();
        pending_nodes.pop();
        auto distance = visited_distance[current];
        if (stop_condition(current)) return distance;
        for (const auto& next : retrieve_neighbours(current)) {
            if (visited_distance.contains(next)) continue;
            visited_distance[next] = distance + 1;
            pending_nodes.push(next);
        }
    }
    return std::nullopt;
}

constexpr auto is_point_inside(const Map& map, const Point& point) noexcept
{
    return point.x >= 0 && point.y >= 0 && point.x < map.scols() && point.y < map.srows();
}

constexpr auto solve_map_part1(const Map& map) noexcept
{
    constexpr std::array kDirections{
        Point{0, -1},
        Point{0, 1},
        Point{-1, 0},
        Point{1, 0},
    };
    auto get_neighbours = [&](const auto& current) {
        return kDirections | std::views::transform([current](auto direction) { return current + direction; }) |
               std::views::filter([&](const auto& point) { return is_point_inside(map, point); }) |
               std::views::filter([&](const auto& point) { return map[point.y, point.x] != kWall; });
    };
    auto is_target = [&](const auto& point) { return map[point.y, point.x] == kShelter; };

    std::size_t distance{0};
    for (std::int64_t y = 0; y < map.srows(); ++y) {
        for (std::int64_t x = 0; x < map.scols(); ++x) {
            if (map[y, x] != kRobot) continue;
            distance += breadth_first_search(Point{.x = x, .y = y}, get_neighbours, is_target).value_or(0);
        }
    }
    return distance;
}

constexpr auto part1(std::string_view input) noexcept
{
    auto maps = parse_input(input);
    return std::ranges::fold_left(maps | std::views::transform(solve_map_part1), 1, std::multiplies<>{});
}

constexpr auto part2(std::string_view input) noexcept
{
    return 0;
}

constexpr std::string_view kExample{
    "###################\n"
    "#@#...#@....#@....#\n"
    "#.#.#.#.###.#.#####\n"
    "#...#.#.#.#.#.#...#\n"
    "#.#####.#.#.#.#.#.#\n"
    "#....S#...#S#...#S#\n"
    "###################\n"
    "\n"
    "#########################\n"
    "#@..#.#@....#@..#.#@....#\n"
    "#.###.#.#####.#.#.#####.#\n"
    "#.....#.#...#.#.#.#.#...#\n"
    "#####.#.#.###.###.#.#.###\n"
    "#....S#....S#....S#....S#\n"
    "#########################\n"
    "\n"
    "#########################\n"
    "#@..#...#@....#.#@......#\n"
    "#.#.#.#.#.#####.#.#.#####\n"
    "#.#...#.#.#.....#.#.....#\n"
    "#.#######.#.###.#.#####.#\n"
    "#...#...#.#...#.#.#...#.#\n"
    "#.#.#.###.###.#.#.###.#.#\n"
    "#.#....S#.....#S#...#..S#\n"
    "#########################\n"};

static_assert(part1(kExample) == 48384);

int main(int argc, char* argv[])
{
    return run_solution(argc, argv, kExample, part1, part2);
}
