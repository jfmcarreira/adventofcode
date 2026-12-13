#include <algorithm>
#include <cstdint>
#include <string_view>
#include <variant>

#include "../common.hpp"

template<class... Ts>
struct overloaded : Ts...
{
    using Ts::operator()...;
};
// explicit deduction guide (not needed as of C++20)
template<class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

struct Accumulator
{
};

using Input = std::variant<Accumulator, std::int64_t>;

struct Greater
{
    std::int64_t value{0};
};

struct Lower
{
    std::int64_t value{0};
};

using Condition = std::variant<Greater, Lower>;

enum class Operator
{
    Addition,
    Subtraction,
};

struct Instruction
{
    Input lhs;
    Input rhs;
    Operator op;
    std::optional<Condition> condition;
};

using Instructions = std::vector<Instruction>;

constexpr auto parse_number(std::string_view input) noexcept -> std::pair<std::int64_t, std::int64_t>
{
    std::size_t count{0};
    while (input.front() == ' ') {
        input = input.substr(1);
        ++count;
    }
    if (input[0] == '+') {
        input = input.substr(1);
        ++count;
    }
    std::size_t index{1};
    ++count;
    if (!is_digit(input[0]) && input[0] != '-') {
        return std::make_pair(1, 0);
    }
    for (; index < input.size(); ++index, ++count) {
        if (!is_digit(input[index])) break;
    }
    return std::make_pair(count, from_chars(input.substr(0, index)));
}

constexpr auto parse_line(std::string_view input) noexcept -> Instruction
{
    input = input.substr(6);
    auto lhs = [&]() -> Input {
        if (input.starts_with("acc")) {
            input = input.substr(3);
            return Accumulator{};
        }
        auto [count, number] = parse_number(input);
        input = input.substr(count);
        return number;
    }();
    input = input.substr(1);
    auto op = [&]() -> Operator {
        switch (input.front()) {
            case '+':
                return Operator::Addition;
            case '-':
                return Operator::Subtraction;
        }
        throw "invalid operation";
    }();
    input = input.substr(2);
    auto rhs = [&]() -> Input {
        if (input.starts_with("acc")) {
            input = input.substr(3);
            return Accumulator{};
        }
        auto [count, number] = parse_number(input);
        input = input.substr(count);
        return number;
    }();
    auto condition = [&]() -> std::optional<Condition> {
        if (!input.starts_with(" if acc ")) {
            return {};
        }
        input = input.substr(8);
        auto condition_op = input.front();
        input = input.substr(2);
        auto [_, condition_number] = parse_number(input);
        switch (condition_op) {
            case '<':
                return Lower{.value = condition_number};
            case '>':
                return Greater{.value = condition_number};
        }
        throw "invalid operation";
    }();

    return {.lhs = lhs, .rhs = rhs, .op = op, .condition = condition};
}

constexpr auto run_instruction(std::int64_t acc, const Instruction ins) noexcept
{
    overloaded condition_visitor{
        [acc](const Greater& arg) { return acc > arg.value; }, [acc](const Lower& arg) { return acc < arg.value; }};

    if (ins.condition && !std::visit(condition_visitor, ins.condition.value())) {
        return acc;
    }
    overloaded visitor{[acc](Accumulator) { return acc; }, [](std::int64_t arg) { return arg; }};
    switch (ins.op) {
        case Operator::Addition:
            return std::visit(visitor, ins.lhs) + std::visit(visitor, ins.rhs);
        case Operator::Subtraction:
            return std::visit(visitor, ins.lhs) - std::visit(visitor, ins.rhs);
    }
}

constexpr auto part1(std::string_view input) noexcept
{
    Instructions instructions;
    parse_input(input, [&](auto line) { instructions.push_back(parse_line(line)); });
    return std::ranges::fold_left(instructions, 2026, run_instruction);
}

constexpr auto part2(std::string_view input) noexcept
{
    return 0;
}

constexpr std::string_view kExample{
    "acc = acc + 48 if acc < 460\n"
    "acc = 1538 - acc\n"
    "acc = 2109 - acc if acc > 1055\n"
    "acc = acc + 513\n"
    "acc = acc + -8 if acc > 1554\n"
    "acc = 3937 - acc\n"
    "acc = 4773 - acc if acc > 2385\n"
    "acc = acc + 1 if acc > 2380\n"
    "acc = 4765 - acc if acc < 2382\n"
    "acc = acc + -1 if acc < 2384\n"
    "acc = 4769 - acc if acc < 2385\n"
    "acc = acc + -359\n"};

static_assert(part1(kExample) == 3545);

int main(int argc, char* argv[])
{
    return run_solution(argc, argv, kExample, part1, part2);
}
