#include <algorithm>

#include "../common.hpp"

using Map = std::vector<std::vector<bool>>;

constexpr auto has_tree(const Map& trees, std::int64_t y, std::int64_t x) noexcept -> bool
{
    if (y < 0) return false;
    if (x < 0) return false;
    if (y >= std::ssize(trees)) return false;
    if (x >= std::ssize(trees.front())) return false;
    return trees[y][x];
}

constexpr auto
square_lookup(const Map& trees, std::int64_t y, std::int64_t x, std::int64_t width, std::int64_t rotation) noexcept
{
    if (!has_tree(trees, y + rotation, x + width)) return false;                     // Top-right
    if (!has_tree(trees, y + width, x - rotation)) return false;                     // Bottom-left
    if (!has_tree(trees, y + width + rotation, x + width - rotation)) return false;  // Bottom-right
    return true;
}

constexpr auto solve(std::string_view input) noexcept -> std::int64_t
{
    Map trees;
    parse_input(input, [&](auto line) {
        std::vector<bool> tree_line(line.size());
        for (std::size_t i = 0; i < line.size(); ++i) {
            tree_line[i] = line[i] == '#';
        }
        trees.push_back(std::move(tree_line));
    });

    // print_elements(trees, [](const auto& tree_line) { return std::format("{}", tree_line); });

    std::int64_t result{0};
    auto height = std::ssize(trees);
    auto width = std::ssize(trees.front());
    for (std::int64_t y = 0; y < height; ++y) {
        for (std::int64_t x = 0; x < width; ++x) {
            if (!trees[y][x]) continue;
            auto remaining = std::min(height - y, width - x);
            for (std::int64_t w = 1; w < remaining; ++w) {
                for (std::int64_t r = 0; r < width + 1; ++r) {
                    if (square_lookup(trees, y, x, w, r)) {
                        ++result;
                    }
                }
            }
        }
    }

    return result;
}

constexpr std::string_view kExample11{
    ".#...\n"
    "....#\n"
    ".....\n"
    "#....\n"
    "...#.\n"};
static_assert(solve(kExample11) == 1);

constexpr std::string_view kExample12{
    "..#..\n"
    ".....\n"
    "#...#\n"
    ".....\n"
    "..#..\n"};
static_assert(solve(kExample12) == 1);

constexpr std::string_view kExample13{
    "#...#\n"
    ".....\n"
    ".....\n"
    ".....\n"
    "#...#\n"};
static_assert(solve(kExample13) == 1);

constexpr std::string_view kExample14{
    "....#..\n"
    ".......\n"
    "#......\n"
    ".......\n"
    "......#\n"
    ".......\n"
    "..#....\n"};
static_assert(solve(kExample14) == 1);

constexpr std::string_view kExample61{
    "..#....\n"
    "....#..\n"
    ".#....#\n"
    "...#...\n"
    "#....#.\n"
    "..#....\n"
    "....#..\n"};
static_assert(solve(kExample61) == 6);

constexpr std::string_view kExample62{
    "#..#..#\n"
    ".......\n"
    ".......\n"
    "#..#..#\n"
    ".......\n"
    ".......\n"
    "#..#..#\n"};
static_assert(solve(kExample62) == 6);

constexpr std::string_view kExample51{
    "#.###\n"
    ".##.#\n"
    "##.##\n"
    ".#.#.\n"
    ".##.#\n"};
static_assert(solve(kExample51) == 5);

constexpr std::string_view kExampleAll{
    "#######\n"
    "#######\n"
    "#######\n"
    "#######\n"
    "#######\n"
    "#######\n"
    "#######\n"};
static_assert(solve(kExampleAll) == 196);

int main(int argc, char* argv[])
{
    run_solution(argc, argv, kExample14, solve);
}
