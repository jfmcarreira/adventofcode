#include <algorithm>
#include <array>
#include <queue>
#include <ranges>
#include <utility>

#include "../common.hpp"
#include "../inplace_vector.hpp"
#include "../matrix.hpp"

struct Point
{
    std::int64_t x{0};
    std::int64_t y{0};

    constexpr auto operator<=>(const Point& other) const noexcept = default;
    constexpr auto operator/(std::int64_t value) const noexcept { return Point{.x = x / value, .y = y / value}; }
    constexpr auto operator*(std::int64_t value) const noexcept { return Point{.x = x * value, .y = y * value}; }
};

constexpr auto operator+(const Point& lhs, const Point& rhs) noexcept
{
    return Point{rhs.x + lhs.x, rhs.y + lhs.y};
};

constexpr auto operator-(const Point& lhs, const Point& rhs) noexcept
{
    return Point{lhs.x - rhs.x, lhs.y - rhs.y};
};

constexpr Point kStart{0, 0};

constexpr std::array kSymbols{
    '|',
    '-',
    'F',
    '7',
    'L',
    'J',
};

using Symbol = char;
using SymbolList = inplace_vector<Symbol, kSymbols.size()>;

enum class Dir : std::uint8_t
{
    Up = 0,
    Down = 1,
    Left = 2,
    Right = 3,
};

constexpr auto opposite(Dir dir) noexcept -> Dir
{
    switch (dir) {
        case Dir::Up:
            return Dir::Down;
        case Dir::Down:
            return Dir::Up;
        case Dir::Left:
            return Dir::Right;
        case Dir::Right:
            return Dir::Left;
    }
    std::unreachable();
}

constexpr auto accept_con(Symbol sym, Dir dir) noexcept -> bool
{
    auto to_dir = [&](std::array<bool, 4> allow_list) -> bool { return allow_list[static_cast<std::uint8_t>(dir)]; };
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

constexpr auto next_direction(Symbol sym) noexcept -> std::array<Point, 2>
{
    switch (sym) {
        case '|':
            return {Point{.x = 0, .y = 1}, Point{.x = 0, .y = -1}};
        case '-':
            return {Point{.x = 1, .y = 0}, Point{.x = -1, .y = 0}};
        case 'F':
            return {Point{.x = 0, .y = 1}, Point{.x = 1, .y = 0}};
        case '7':
            return {Point{.x = 0, .y = 1}, Point{.x = -1, .y = 0}};
        case 'L':
            return {Point{.x = 1, .y = 0}, Point{.x = 0, .y = -1}};
        case 'J':
            return {Point{.x = 0, .y = -1}, Point{.x = -1, .y = 0}};
    };
    return {Point{0, 0}, Point{0, 0}};
}

constexpr auto next_direction(const Point& last, const Point& current, Symbol sym) noexcept -> Point
{
    auto dir = next_direction(sym);
    if (current + dir[0] != last) {
        return current + dir[0];
    }
    return current + dir[1];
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

constexpr auto is_valid(const Matrix<Symbol>& map, std::int64_t y, std::int64_t x, Symbol sym) noexcept
{
    auto valid_up = [&](auto y, auto x, auto sym) -> bool {
        auto other = y > 0 && accept_con(map[y - 1, x], Dir::Down);
        if (accept_con(sym, Dir::Up)) return other;
        return (y <= 0 || !other || map[y - 1, x] == '.');
    };
    auto valid_down = [&](auto y, auto x, auto sym) -> bool {
        auto other = y + 1 < map.rows && accept_con(map[y + 1, x], Dir::Up);
        if (accept_con(sym, Dir::Down)) return other;
        return (y + 1 >= map.rows || !other || map[y + 1, x] == '.');
    };
    auto valid_left = [&](auto y, auto x, auto sym) -> bool {
        auto other = x > 0 && accept_con(map[y, x - 1], Dir::Right);
        if (accept_con(sym, Dir::Left)) return other;
        return (x <= 0 || !other || map[y, x - 1] == '.');
    };
    auto valid_right = [&](auto y, auto x, auto sym) -> bool {
        auto other = x + 1 < map.cols && accept_con(map[y, x + 1], Dir::Left);
        if (accept_con(sym, Dir::Right)) return other;
        return (x + 1 >= map.cols || !other || map[y, x + 1] == '.');
    };
    return valid_up(y, x, sym) && valid_down(y, x, sym) && valid_left(y, x, sym) && valid_right(y, x, sym);
}

constexpr auto compute_damage_candidates(const Matrix<Symbol>& map, Matrix<SymbolList>& candidates) noexcept
{
    for (std::size_t y = 0; y < map.rows; ++y) {
        for (std::size_t x = 0; x < map.cols; ++x) {
            if (map[y, x] != '.') continue;
            if (candidates[y, x].empty()) {
                candidates[y, x] = kSymbols | std::views::filter([&](auto sym) { return is_valid(map, y, x, sym); }) |
                                   std::ranges::to<SymbolList>();
                continue;
            }
            candidates[y, x] = candidates[y, x] |
                               std::views::filter([&](auto sym) { return is_valid(map, y, x, sym); }) |
                               std::ranges::to<SymbolList>();
        }
    }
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

constexpr auto fill_damage(Matrix<Symbol>& map) noexcept
{
    Matrix<SymbolList> candidates{map.rows, map.cols};
    compute_damage_candidates(map, candidates);
    while (true) {
        if (!fill_damage(candidates, map)) return candidates;
        compute_damage_candidates(map, candidates);
    }
}

constexpr auto part1(std::string_view input) noexcept
{
    Matrix<Symbol> map;
    parse_input(input, [&](auto line) { map.push_row(line | std::ranges::to<std::vector>()); });
    fill_damage(map);
    return compute_time(map);
}

template<typename T>
constexpr void print(const Matrix<T>& matrix) noexcept
{
    if !consteval {
        for (std::size_t r = 0; r < matrix.rows; ++r) {
            for (std::size_t c = 0; c < matrix.cols; ++c) {
                std::print("{}", matrix[r, c]);
            }
            std::println();
        }
        std::println();
    }
}

constexpr auto is_map_complete(const Matrix<Symbol>& map) noexcept -> bool
{
    Point last = kStart;
    Point current = kStart;
    std::size_t count{0};
    while (true) {
        auto sym = map[current.y, current.x];
        if (sym == '.' || sym == '#') {
            return false;
        }
        ++count;
        auto next = next_direction(last, current, sym);
        if (next == kStart) {
            break;
        }
        last = current;
        current = next;
    }
    auto hashtags = std::ranges::count(map, '#');
    count += hashtags;
    auto expected = map.count();
    return count == expected;
}

constexpr auto breadth_first_search(const Matrix<Symbol>& map) -> bool
{
    constexpr std::array kDirections{
        Point{0, -1},  // Up
        Point{0, 1},   // Down
        Point{-1, 0},  // Left
        Point{1, 0},   // Right
    };

    std::queue<Point> pending_nodes;
    Matrix<std::uint8_t> visited{map.rows, map.cols};
    std::ranges::fill(visited, 0);

    pending_nodes.push(kStart);
    visited[kStart.y, kStart.x] = 1;

    std::size_t count{0};

    while (!pending_nodes.empty()) {
        auto current = pending_nodes.front();
        pending_nodes.pop();
        ++count;

        for (std::size_t i = 0; i < kDirections.size(); ++i) {
            auto next = current + kDirections[i];

            if (next.x < 0 || next.y < 0 || next.x >= map.cols || next.y >= map.rows) continue;

            if (visited[next.y, next.x]) continue;

            auto dir = static_cast<Dir>(i);
            if (!accept_con(map[current.y, current.x], dir)) continue;
            if (!accept_con(map[next.y, next.x], opposite(dir))) continue;

            visited[next.y, next.x] = 1;
            pending_nodes.push(next);
        }
    }

    return count + std::ranges::count(map, '#') == map.count();
}

constexpr auto test_candidates(Point last, Point current, Matrix<Symbol>& map) noexcept -> bool
{
    auto candidate_map = fill_damage(map);

    bool is_clean{true};
    for (std::size_t y = 0; y < map.rows; ++y) {
        for (std::size_t x = 0; x < map.cols; ++x) {
            const auto sym = map[y, x];
            if (sym == '#') continue;
            if (sym == '.') {
                is_clean = false;
                if (candidate_map[y, x].empty()) return false;
            } else if (!is_valid(map, y, x, sym)) {
                return false;
            }
        }
    }

    if (is_clean) {
        return is_map_complete(map);
    }

    if (!breadth_first_search(map)) {
        return false;
    }

    while (true) {
        auto sym = map[current.y, current.x];
        if (sym == '.') {
            const auto& candidates = candidate_map[current.y, current.x];
            for (const auto& c : candidates) {
                auto filled_map = map;
                filled_map[current.y, current.x] = c;
                if (!test_candidates(last, current, filled_map)) {
                    continue;
                }
                std::swap(map, filled_map);
                return true;
            }
            break;
        }
        auto next = next_direction(last, current, sym);
        if (next == kStart) {
            return false;
        }
        last = current;
        current = next;
    }
    return false;
}

constexpr auto part2(std::string_view input) noexcept
{
    Matrix<Symbol> map;
    parse_input(input, [&](auto line) { map.push_row(line | std::ranges::to<std::vector>()); });
    test_candidates(kStart, kStart, map);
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
// static_assert(part2(kExample) == 662985);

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
// static_assert(part2(kExampleLarge) == 2663193);

int main(int argc, char* argv[])
{
    return run_solution(argc, argv, kExample, part1, part2);
}
