#include <algorithm>
#include <array>
#include <functional>
#include <map>
#include <ranges>
#include <string_view>

#include "../common.hpp"
#include "../constexpr_queue.hpp"
#include "../matrix.hpp"

constexpr char kRobot{'@'};
constexpr char kWall{'#'};
constexpr char kPath{'.'};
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

constexpr auto is_point_inside(const Map& map, const Point& point) noexcept
{
    return point.x >= 0 && point.y >= 0 && point.x < map.scols() && point.y < map.srows();
}

constexpr auto find_maps_width(const Map& map)
{
    for (std::size_t x = 1; x < map.cols; ++x) {
        bool found_split{true};
        for (std::size_t y = 0; y < map.rows; ++y) {
            if (map[y, x] == kWall) continue;
            found_split = false;
            break;
        }
        if (found_split) return x - 1;
    }
    throw std::logic_error("could not found map width");
}

constexpr auto split_maps(const Map& map) noexcept
{
    auto width = find_maps_width(map);
    auto map_count = (map.cols - 1) / (width + 1);
    std::vector<Map> maps(map_count, Map{map.rows - 2, width});
    for (std::size_t m = 0; m < map_count; ++m) {
        for (std::int64_t x = 0; x < width; ++x) {
            for (std::int64_t y = 0; y < map.srows() - 2; ++y) {
                maps[m][y, x] = map[y + 1, x + m * width + m + 1];
            }
        }
    }
    return maps;
}

constexpr auto solve_map_path(const Map& map) noexcept -> std::int64_t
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

    auto target = [&]() -> Point {
        for (std::int64_t y = 0; y < map.srows(); ++y) {
            for (std::int64_t x = 0; x < map.scols(); ++x) {
                if (map[y, x] == kShelter) return {.x = x, .y = y};
            }
        }
        throw std::logic_error("could not found shelter");
    }();

    constexpr Point kStart{0, 0};
    constexpr_queue<Point> pending_nodes;
    std::map<Point, std::size_t> visited;
    pending_nodes.push(kStart);
    visited[kStart] = 0;
    while (!pending_nodes.empty()) {
        auto current = pending_nodes.front();
        pending_nodes.pop();
        auto distance = visited[current];
        if (current == target) {
            return visited[current];
        }
        for (const auto& next : get_neighbours(current)) {
            if (visited.contains(next)) continue;
            visited[next] = distance + 1;
            pending_nodes.push(next);
        }
    }
    return 0;
}

constexpr auto part1(std::string_view input) noexcept
{
    auto map_sets = parse_input(input);
    return std::ranges::fold_left(
        map_sets | std::views::transform([](const auto& map) {
            return std::ranges::fold_left(
                split_maps(map) | std::views::transform([](const auto& map) { return solve_map_path(map); }),
                0,
                std::plus<>{});
        }),
        1,
        std::multiplies<>{});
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
