#include <cassert>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>

#include "../common.hpp"

using NodeId = std::string;

const std::string kShovel{"Shovel"};

struct Point
{
    std::int64_t x{-1};
    std::int64_t y{-1};

    constexpr auto operator==(const Point& other) const noexcept -> bool = default;
    constexpr auto operator/(std::int64_t value) noexcept { return Point{x / 2, y / value}; };
    constexpr auto operator*(std::int64_t value) noexcept { return Point{x * 2, y * value}; };
};

constexpr auto operator+(const Point& lhs, const Point& rhs) noexcept
{
    return Point{rhs.x + lhs.x, rhs.y + lhs.y};
};

constexpr auto operator-(const Point& lhs, const Point& rhs) noexcept
{
    return Point{lhs.x - rhs.x, lhs.y - rhs.y};
};

struct PointDelta
{
    Point delta;
    NodeId origin;
};

struct PointBetween
{
    NodeId lhs;
    NodeId rhs;
};

struct Node
{
    std::variant<Point, PointDelta, PointBetween> location;
};

using Nodes = std::unordered_map<NodeId, Node>;

class Visitor
{
public:
    constexpr Visitor(Nodes& nodes) : nodes_{nodes} {}
    constexpr auto operator()(const Point& location) noexcept -> Point { return location; }
    constexpr auto operator()(const PointDelta& location) noexcept -> Point
    {
        auto& origin_node = nodes_[location.origin];
        auto origin_point = std::visit(Visitor{nodes_}, origin_node.location);
        return origin_point + location.delta;
    }
    constexpr auto operator()(const PointBetween& location) noexcept -> Point
    {
        auto& lhs_node = nodes_[location.lhs];
        auto lhs_point = std::visit(Visitor{nodes_}, lhs_node.location);
        auto& rhs_node = nodes_[location.rhs];
        auto rhs_point = std::visit(Visitor{nodes_}, rhs_node.location);
        return (lhs_point + rhs_point) / 2;
    }

private:
    Nodes& nodes_;
};

constexpr auto parse_id(std::string_view& input) noexcept -> NodeId
{
    if (input.starts_with("SHOVEL")) {
        input = input.substr(6);
        return kShovel;
    }
    std::size_t index{1};
    for (; index < input.size(); ++index) {
        if (input[index] == ' ') break;
    }
    NodeId id{input.substr(0, index)};
    input = input.substr(index);  // Remove id
    return id;
}

constexpr auto parse_number(std::string_view input) noexcept -> std::pair<std::int64_t, std::int64_t>
{
    std::size_t count{0};
    if (input[0] == '+') {
        input = input.substr(1);
        ++count;
    }
    std::size_t index{1};
    ++count;
    if (!std::isdigit(input[0]) && input[0] != '-') {
        return std::make_pair(1, 0);
    }
    for (; index < input.size(); ++index, ++count) {
        if (!is_digit(input[index])) break;
    }
    return std::make_pair(count, from_chars(input.substr(0, index)));
}

constexpr auto parse_line(std::string_view input) noexcept -> std::pair<NodeId, Node>
{
    auto node_id = parse_id(input);
    input = input.substr(1);

    if (input.starts_with("is at ")) {
        input = input.substr(6);
        auto [count_x, x] = parse_number(input);
        input = input.substr(count_x + 1);
        auto [_, y] = parse_number(input);
        return std::make_pair(node_id, Node{.location = Point{x, y}});
    }
    if (input.starts_with("is between ")) {
        input = input.substr(11);
        auto lhs_id = parse_id(input);
        assert(input.starts_with(" and "));
        input = input.substr(5);
        auto rhs_id = parse_id(input);
        return std::make_pair(node_id, Node{.location = PointBetween{.lhs = lhs_id, .rhs = rhs_id}});
    }
    if (input.starts_with("is ")) {
        input = input.substr(3);
        auto [count_x, x] = parse_number(input);
        input = input.substr(count_x + 1);
        auto [count_y, y] = parse_number(input);
        input = input.substr(count_y + 1);
        assert(input.starts_with("from "));
        input = input.substr(5);
        auto origin_id = parse_id(input);
        return std::make_pair(node_id, Node{.location = PointDelta{.delta = {x, y}, .origin = origin_id}});
    }
    assert(false);
    return {};
}

constexpr auto solve(std::string_view input) noexcept -> std::string
{
    Nodes nodes;
    parse_input(input, [&](auto line) {
        auto [id, node] = parse_line(line);
        nodes[id] = node;
    });
    auto shovel = std::visit(Visitor{nodes}, nodes[kShovel].location);
    return std::format("{},{}", shovel.x, shovel.y);
}

constexpr std::string_view kExample{
    "A is at 10606,13707\n"
    "B is +17,-161 from A\n"
    "C is -91,+60 from D\n"
    "E is at 10379,13888\n"
    "G is +0,-0 from H\n"
    "SHOVEL is between F and C\n"
    "F is at 9960,13817\n"
    "D is between E and B\n"};

int main(int argc, char* argv[])
{
    run_solution(argc, argv, kExample, solve);
}
