#include <algorithm>
#include <functional>
#include <ranges>
#include <vector>

#include "../common.hpp"

constexpr std::string_view kExampleInput{"roygbv"};

constexpr std::array kPath{
    'r',
    'o',
    'y',
    'g',
    'b',
    'v',
};

constexpr auto solve(std::string_view input) noexcept -> std::int64_t
{
    std::int64_t result{0};
    for (auto letter : input) {
        while (true) {
            ++result;
            if (letter == kPath[result % kPath.size()]) break;
        }
    }
    return result;
}

int main(int argc, char* argv[])
{
    static_assert(solve("roygbv") == 11);
    static_assert(solve("vbgyor") == 30);
    static_assert(solve("vvvvvv") == 35);
    static_assert(solve(kExampleInput) == 11);
    run_solution(argc, argv, kExampleInput, solve);
}
