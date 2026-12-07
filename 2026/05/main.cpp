#include <algorithm>
#include <ranges>
#include <string>
#include <variant>

#include "../common.hpp"

constexpr std::size_t kMaxChars{4};

struct Append
{
    std::string_view number;
};

struct Multiplication
{
    std::int64_t number{0};
};

struct Division
{
    std::int64_t number{0};
};

struct Replace
{
    char lhs;
    char rhs;
};

struct Octal
{
};

struct Remove
{
};

using Operation = std::variant<Append, Multiplication, Division, Replace, Octal, Remove>;

class Visitor
{
public:
    constexpr Visitor(std::string_view input) : input_{input} {}
    constexpr auto operator()(const Append& op) noexcept -> std::string
    {
        return std::string{input_} + std::string{op.number};
    }
    constexpr auto operator()(const Multiplication& op) noexcept -> std::string
    {
        return to_chars(from_chars(input_) * op.number);
    }
    constexpr auto operator()(const Division& op) noexcept -> std::string
    {
        return to_chars(from_chars(input_) / op.number);
    }
    constexpr auto operator()(const Replace& op) noexcept -> std::string
    {
        std::string result{input_};
        std::ranges::transform(result, result.begin(), [&](auto input) {
            if (input == op.lhs) return op.rhs;
            return input;
        });
        return result;
    }
    constexpr auto operator()(const Octal&) noexcept -> std::string
    {
        auto number = from_chars(input_);
        return to_chars(number, 8);
    }
    constexpr auto operator()(const Remove&) noexcept -> std::string
    {
        if (input_.size() < 2) return "0";
        std::string result{input_};
        result.pop_back();
        return result;
    }

private:
    std::string_view input_;
};

constexpr auto parse_number(std::string_view input) noexcept -> std::pair<std::int64_t, std::optional<std::string_view>>
{
    std::size_t index{1};
    for (; index < input.size(); ++index) {
        if (!is_digit(input[index])) break;
    }
    return std::make_pair(index, input.substr(0, index));
}

constexpr auto parse_operation(std::string_view input) noexcept -> Operation
{
    if (input == "[oct]") {
        return Octal{};
    }
    if (input == "[bksp]") {
        return Remove{};
    }
    input = input.substr(1);  // remove [
    if (input[0] == '*') {
        auto [count, number] = parse_number(input.substr(1));
        return Multiplication{.number = from_chars(number.value())};
    }
    if (input[0] == '/') {
        auto [count, number] = parse_number(input.substr(1));
        return Division{.number = from_chars(number.value())};
    }

    auto [count, lhs] = parse_number(input);
    if (input.contains("->")) {
        input = input.substr(count);
        input = input.substr(2);  // Advance "->"
        auto [_, rhs] = parse_number(input);
        return Replace{.lhs = lhs.value()[0], .rhs = rhs.value()[0]};
    }
    return Append{.number = lhs.value()};
}

constexpr auto is_valid(std::string_view input) noexcept
{
    return input.size() <= kMaxChars;
}

constexpr auto solve(std::string_view input) noexcept -> std::int64_t
{
    std::vector<Operation> actions;
    parse_input(input, ' ', [&](auto input) { actions.push_back(parse_operation(input)); });

    std::vector<std::string> results;
    auto test_combination = [&](this auto&& self, std::string_view input) noexcept {
        if (!is_valid(input)) return;
        results.push_back(std::string{input});
        for (std::size_t i = 0; i < actions.size(); ++i) {
            auto result = std::visit(Visitor{input}, actions[i]);
            if (result == "0") continue;
            auto found_result = std::ranges::find(results, result) != results.end();
            if (found_result) continue;
            self(result);
        }
    };
    test_combination("0");

    remove_duplicates(results);
    auto numbers = std::views::transform(results, [](const auto& elem) { return from_chars(elem); }) |
                   std::ranges::to<std::vector>();
    remove_duplicates(numbers);
    return std::ranges::fold_left(numbers, 0, [](const auto& result, const auto& elem) { return result + elem; });
}

constexpr std::string_view kExample{"[9] [*9] [/2] [1->9] [oct] [bksp]"};

int main(int argc, char* argv[])
{
    run_solution(argc, argv, kExample, solve);
}
