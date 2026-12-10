#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <ranges>

#include "../common.hpp"
#include "../matrix.hpp"

using Symbol = char;

using SymbolList = std::vector<Symbol>;

enum class Dir
{
    Up,
    Down,
    Left,
    Right,
};

template<typename T>
constexpr void print(const Matrix<T>& matrix) noexcept
{
    if !consteval {
        for (std::size_t r = 0; r < matrix.rows; ++r) {
            std::println("{:s}", matrix[r]);
        }
        std::print("\n");
    }
}

constexpr std::array kSymbols{
    '|',
    '-',
    'F',
    '7',
    'L',
    'J',
};

constexpr auto accept_con(Symbol sym, Dir dir) noexcept -> bool
{
    auto to_dir = [&](std::array<bool, 4> allow_list) -> bool { return allow_list[static_cast<std::int64_t>(dir)]; };
    switch (sym) {
        case '.':
            return to_dir({true, true, true, true});
        case '|':
            return to_dir({true, true, false, false});
        case '-':
            return to_dir({false, false, true, true});
        case 'F':
            return to_dir({false, true, false, true});
        case '7':
            return to_dir({false, true, true, false});
        case 'L':
            return to_dir({true, false, false, true});
        case 'J':
            return to_dir({true, false, true, false});
    };
    return false;
}

constexpr auto compute_time(const Matrix<Symbol>& map) noexcept
{
    constexpr std::array kTimes{
        std::pair{'.', 0},
        std::pair{'#', 0},
        std::pair{'|', 2},
        std::pair{'-', 3},
        std::pair{'F', 5},
        std::pair{'7', 7},
        std::pair{'L', 11},
        std::pair{'J', 13},
    };

    std::int64_t result{0};
    for (std::size_t y = 0; y < map.rows; ++y) {
        for (std::size_t x = 0; x < map.cols; ++x) {
            auto found_time = std::ranges::find_if(kTimes, [&](const auto& time) { return time.first == map[y, x]; });
            auto factor = 1 + y + x * 1000;
            result += found_time->second * factor;
        }
    }
    return result;
}

constexpr auto compute_damage_candidates(const Matrix<Symbol>& map) noexcept
{
    auto valid_up = [&](auto y, auto x, auto sym) -> bool {
        auto other = y > 0 && accept_con(map[y - 1, x], Dir::Down);
        if (accept_con(sym, Dir::Up)) return other;
        auto other_ignore = y > 0 && map[y - 1, x] == '.';
        return (y == 0 || !other || other_ignore);
    };
    auto valid_down = [&](auto y, auto x, auto sym) -> bool {
        auto other = y + 1 < map.rows && accept_con(map[y + 1, x], Dir::Up);
        if (accept_con(sym, Dir::Down)) return other;
        auto other_ignore = y + 1 < map.rows && map[y + 1, x] == '.';
        return (y + 1 == map.rows || !other || other_ignore);
    };
    auto valid_left = [&](auto y, auto x, auto sym) -> bool {
        auto other = x > 0 && accept_con(map[y, x - 1], Dir::Right);
        if (accept_con(sym, Dir::Left)) return other;
        auto other_ignore = x > 0 && map[y, x - 1] == '.';
        return (x == 0 || !other || other_ignore);
    };
    auto valid_right = [&](auto y, auto x, auto sym) -> bool {
        auto other = x + 1 < map.cols && accept_con(map[y, x + 1], Dir::Left);
        if (accept_con(sym, Dir::Right)) return other;
        auto other_ignore = x + 1 < map.cols && map[y, x + 1] == '.';
        return (x + 1 == map.cols || !other || other_ignore);
    };

    auto valid = [&](auto y, auto x, auto sym) {
        auto up = valid_up(y, x, sym);
        auto down = valid_down(y, x, sym);
        auto left = valid_left(y, x, sym);
        auto right = valid_right(y, x, sym);
        return up && down && left && right;
    };

    Matrix<SymbolList> candidates{map.rows, map.cols};
    for (std::size_t y = 0; y < map.rows; ++y) {
        for (std::size_t x = 0; x < map.cols; ++x) {
            if (map[y, x] != '.') continue;
            candidates[y, x] = kSymbols | std::views::filter([&](auto sym) { return valid(y, x, sym); }) |
                               std::ranges::to<std::vector>();
        }
    }
    return candidates;
}

constexpr auto fill_damage(const Matrix<SymbolList>& candidates, Matrix<Symbol>& map) noexcept
{
    bool changed{false};
    for (std::size_t y = 0; y < map.rows; ++y) {
        for (std::size_t x = 0; x < map.cols; ++x) {
            if (map[y, x] != '.') continue;
            if (candidates[y, x].empty()) continue;
            if (candidates[y, x].size() == 1) {
                map[y, x] = candidates[y, x].front();
                changed = true;
            }
        }
    }
    return changed;
}

constexpr auto part1(std::string_view input) noexcept
{
    Matrix<Symbol> map;
    parse_input(input, [&](auto line) { map.push_row(line | std::ranges::to<std::vector>()); });
    while (true) {
        auto candidates = compute_damage_candidates(map);
        if (!fill_damage(candidates, map)) break;
    }
    return compute_time(map);
}

constexpr std::string_view kTinyExample{
    "F-7\n"
    "|#|\n"
    "L-J\n"};

static_assert(part1(kTinyExample) == 50104);

constexpr std::string_view kExample{
    "...#..\n"
    "......\n"
    "F...F.\n"
    "L..7..\n"
    "......\n"
    "...#..\n"};

static_assert(part1(kExample) == 290521);

constexpr std::string_view kExampleLarge{
    "..........\n"
    ".|.F..|...\n"
    "..|....-..\n"
    "...L.F-..J\n"
    "L...#...-.\n"
    ".....-...|\n"
    "..7#L..|..\n"
    "|.........\n"
    "..||..-.-.\n"
    "..........\n"};

static_assert(part1(kExampleLarge) == 1853455);

int main(int argc, char* argv[])
{
    return run_solution(argc, argv, kExample, part1);
}
