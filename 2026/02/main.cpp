#include <algorithm>
#include <string>

#include "../common.hpp"

constexpr std::array kPath{
    'r',
    'o',
    'y',
    'g',
    'b',
    'v',
};

constexpr std::array kOptPath{
    'r',
    'v',
    'b',
    'g',
    'y',
    'o',
};

constexpr auto solve(std::string_view input) noexcept -> std::int64_t
{
    std::string mutable_input{input};
    std::ranges::sort(mutable_input, [&](auto lhs, auto rhs) {
        return std::distance(std::ranges::find(kOptPath, lhs), std::ranges::find(kOptPath, rhs)) > 0;
    });

    print_elements(mutable_input);

    std::int64_t result{0};
    for (auto letter : mutable_input) {
        while (true) {
            ++result;
            if (letter == kPath[result % kPath.size()]) break;
        }
    }
    return result;
}

int main(int argc, char* argv[])
{
    static_assert(solve("rybryb") == 32);
    static_assert(solve("vrvbvg") == 33);
    static_assert(solve("groovyyoyo") == 55);
    static_assert(solve("roygbvroygbvroygbv") == 103);
    run_solution(argc, argv, "rybryb", solve);
}
