#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <map>
#include <queue>
#include <ranges>
#include <vector>

#include "../common.hpp"

struct Point
{
    std::int64_t x{-1};
    std::int64_t y{-1};

    constexpr auto operator==(const Point& other) const noexcept -> bool = default;
};

constexpr auto operator+(const Point& lhs, const Point& rhs) noexcept
{
    return Point{rhs.x + lhs.x, rhs.y + lhs.y};
};

constexpr auto operator-(const Point& lhs, const Point& rhs) noexcept
{
    return Point{lhs.x - rhs.x, lhs.y - rhs.y};
};

struct Connection
{
    std::int64_t id;
    std::vector<std::int64_t> destinations;
    Point position;
};

using Nodes = std::map<std::int64_t, Connection>;

constexpr auto cross_product(Point lhs, Point rhs)
{
    return lhs.x * rhs.y - lhs.y * rhs.x;
}

constexpr auto dot_product(const Point& a, const Point& b)
{
    return a.x * b.x + a.y * b.y;
}

constexpr auto parse_number(std::string_view input) noexcept -> std::pair<std::int64_t, std::int64_t>
{
    std::size_t index{1};
    for (; index < input.size(); ++index) {
        if (!is_digit(input[index])) break;
    }
    return std::make_pair(index, from_chars(input.substr(0, index)));
}

constexpr auto parse_node(std::string_view input) noexcept -> Connection
{
    auto [count, number] = parse_number(input);
    Connection con;
    con.id = number;
    input = input.substr(count);
    while (!input.empty()) {
        input = input.substr(1);
        auto [count, number] = parse_number(input);
        con.destinations.push_back(number);
        input = input.substr(count);
    }
    return con;
}

constexpr void remove_node(Nodes& nodes, std::int64_t id) noexcept
{
    std::erase_if(nodes, [&](const auto& node) { return node.first == id; });
    for (auto& node : nodes) {
        std::erase_if(node.second.destinations, [&](const auto& node) { return node == id; });
    }
}

constexpr auto breadth_first_search(const Nodes& nodes, std::int64_t start, std::int64_t lookup_id) noexcept
    -> std::int64_t
{
    std::queue<std::int64_t> pending_nodes;
    std::map<std::int64_t, std::int64_t> distances;

    pending_nodes.push(start);
    distances[start] = 0;

    while (!pending_nodes.empty()) {
        auto current = pending_nodes.front();
        pending_nodes.pop();

        if (current == lookup_id) return distances[current];

        auto found_node = nodes.find(current);
        for (const auto& node : found_node->second.destinations) {
            if (distances.contains(node)) continue;
            distances[node] = distances[current] + 1;
            pending_nodes.push(node);
        }
    }

    return std::numeric_limits<std::int64_t>::max();
}

template<typename F>
constexpr void transform_nodes(Nodes& nodes, F&& unary_op) noexcept
{
    for (auto& [_, node] : nodes) {
        node.position = unary_op(node.position);
    }
}

constexpr auto solve_implementation(std::string_view input, std::span<const Point> expected, int64_t node_id) noexcept
{
    Nodes nodes;
    parse_input(input, [&](auto line) {
        auto node = parse_node(line);
        nodes[node.id] = node;
    });

    // Add missing nodes
    for (const auto& [id, node] : nodes) {
        for (auto& destination : node.destinations) {
            if (nodes.contains(destination)) continue;
            nodes[destination] = {.id = destination, .destinations = {}, .position = {}};
        }
    }

    // Fill missing connections
    for (auto& [id, node] : nodes) {
        for (const auto& [other_id, other_node] : nodes) {
            if (other_id == id) continue;
            if (std::ranges::find(other_node.destinations, id) == other_node.destinations.end()) continue;
            node.destinations.push_back(other_id);
        }
        remove_duplicates(node.destinations);
    }

    auto corners = std::views::filter(nodes, [](const auto& node) { return node.second.destinations.size() == 2; });
    auto left_corner = corners.front().first;

    nodes[left_corner].position = Point{.x = 0, .y = 0};

    std::vector<std::pair<std::int64_t, std::int64_t>> distances;
    distances.reserve(3);
    for (const auto& [id, node] : corners | std::views::drop(1)) {
        auto distance = breadth_first_search(nodes, left_corner, id);
        distances.push_back(std::make_pair(id, distance));
    }
    std::ranges::sort(distances, [](const auto& lhs, const auto& rhs) { return lhs.second < rhs.second; });
    auto right_corner = distances[0].first;
    auto corner_distance = distances[0].second;
    nodes[right_corner].position = {.x = corner_distance, .y = 0};

    for (auto& [id, node] : nodes) {
        auto distance_left = breadth_first_search(nodes, left_corner, id);
        auto distance_right = breadth_first_search(nodes, right_corner, id);
        node.position = {
            .x = (distance_left - distance_right + corner_distance) / 2,
            .y = (distance_left + distance_right - corner_distance) / 2};
    }

    const auto q1 = expected[0];
    const auto U = expected[1] - q1;
    const auto V = expected[2] - q1;

    auto p1 = nodes[1].position;
    auto u = nodes[2].position - p1;
    auto v = nodes[3].position - p1;

    auto det = cross_product(u, v);

    auto a = (U.x * v.y - V.x * u.y) / det;
    auto b = (V.x * u.x - U.x * v.x) / det;
    auto c = (U.y * v.y - V.y * u.y) / det;
    auto d = (V.y * u.x - U.y * v.x) / det;

    transform_nodes(nodes, [&](auto p) {
        p = p - p1;
        return Point{.x = a * p.x + b * p.y, .y = c * p.x + d * p.y} + q1;
    });

    auto target_positions = nodes[node_id].position;
    return std::format("{},{}", target_positions.x, target_positions.y);
}

constexpr auto solve(std::string_view input) noexcept
{
    constexpr std::array kExpectedCoordinates{
        Point{47, 30},
        Point{29, 59},
        Point{56, 35},
    };
    return solve_implementation(input, kExpectedCoordinates, 2026);
}

constexpr std::string_view kExample{
    "7-8\n"
    "6-9,8\n"
    "1-4,6\n"
    "5-7,6,2\n"
    "9-2,4\n"
    "3-1\n"
    "8-3\n"};

constexpr auto solve_example(std::string_view input) noexcept
{
    constexpr std::array kExpectedCoordinates{
        Point{11, 20},
        Point{10, 22},
        Point{12, 20},
    };
    return solve_implementation(input, kExpectedCoordinates, 7);
}

int main(int argc, char* argv[])
{
    run_solution(argc, argv, kExample, solve);
}
