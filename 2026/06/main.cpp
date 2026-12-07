#include <algorithm>
#include <ranges>
#include <vector>

#include "../common.hpp"

struct Connection
{
    std::int64_t id;
    std::vector<std::int64_t> destinations;
};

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

constexpr void remove_node(std::vector<Connection>& nodes, std::int64_t id) noexcept
{
    std::erase_if(nodes, [&](const auto& node) { return node.id == id; });
    for (auto& node : nodes) {
        std::erase_if(node.destinations, [&](const auto& node) { return node == id; });
    }
}

constexpr auto solve(std::string_view input) noexcept -> std::int64_t
{
    std::vector<Connection> nodes;
    parse_input(input, [&](auto line) { nodes.push_back(parse_node(line)); });

    for (std::size_t i = 0; i < nodes.size(); ++i) {
        for (auto& destination : nodes[i].destinations) {
            if (std::ranges::find(nodes, destination, &Connection::id) != nodes.end()) continue;
            nodes.push_back({.id = destination, .destinations = {}});
        }
    }

    for (auto& node : nodes) {
        for (auto& other : nodes) {
            if (other.id == node.id) continue;
            if (std::ranges::find(other.destinations, node.id) == other.destinations.end()) continue;
            node.destinations.push_back(other.id);
        }
        remove_duplicates(node.destinations);
    }

    while (nodes.size() > 1) {
        auto ids_to_remove = std::views::filter(nodes, [](const auto& node) { return node.destinations.size() <= 3; }) |
                             std::views::transform([](const auto& node) { return node.id; }) |
                             std::ranges::to<std::vector>();
        for (auto& id : ids_to_remove) {
            remove_node(nodes, id);
        }
    }

    return nodes.front().id;
}

constexpr std::string_view kExample{
    "7-8\n"
    "6-9,8\n"
    "1-4,6\n"
    "5-7,6,2\n"
    "9-2,4\n"
    "3-1\n"
    "8-3\n"};

static_assert(solve(kExample) == 6);

int main(int argc, char* argv[])
{
    run_solution(argc, argv, kExample, solve);
}
