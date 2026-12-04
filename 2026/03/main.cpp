#include <algorithm>

#include "../common.hpp"

constexpr std::string_view kExample1{
    "#.###\n"
    ".##.#\n"
    "##.##\n"
    ".#.#.\n"
    ".##.#\n"};

constexpr std::string_view kExample2{
    ".#..#\n"
    ".....\n"
    ".....\n"
    ".#..#\n"
    ".....\n"};

constexpr std::string_view kExample3{
    "#...#..\n"
    ".......\n"
    "..#...#\n"
    ".......\n"
    "#...#..\n"
    ".......\n"
    "..#...#\n"};

constexpr std::string_view kExample30{
    "#####\n"
    "#####\n"
    "#####\n"
    "#####\n"
    "#####\n"};

constexpr auto solve(std::string_view input) noexcept -> std::int64_t
{
    std::vector<std::vector<bool>> trees;
    parse_input(input, [&](auto line) {
        std::vector<bool> tree_line(line.size());
        for (std::size_t i = 0; i < line.size(); ++i) {
            tree_line[i] = line[i] == '#';
        }
        trees.push_back(std::move(tree_line));
    });

    // print_elements(trees, [](const auto& tree_line) { return std::format("{}", tree_line); });

    std::int64_t result{0};
    auto height = trees.size();
    auto width = trees.front().size();
    for (std::size_t y = 0; y < height; ++y) {
        for (std::size_t x = 0; x < width; ++x) {
            if (!trees[y][x]) continue;
            auto remaining = std::min(height - y, width - x);
            for (std::size_t i = 1; i < remaining; ++i) {
                if (!trees[y + i][x]) continue;
                if (!trees[y][x + i]) continue;
                if (!trees[y + i][x + i]) continue;
                ++result;
            }
        }
    }

    return result;
}

int main(int argc, char* argv[])
{
    static_assert(solve(kExample1) == 1);
    static_assert(solve(kExample2) == 1);
    static_assert(solve(kExample3) == 2);
    static_assert(solve(kExample30) == 30);
    run_solution(argc, argv, kExample2, solve);
}
