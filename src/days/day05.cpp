#include "prelude.hpp"

namespace
{

constexpr std::string_view example = R"(
[9] [*9] [/2] [1->9] [oct] [bksp]
)";

int parseInt(std::string_view sv) {
    int value;

    auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), value);

    if (ec != std::errc {} || ptr != sv.data() + sv.size())
        throw std::invalid_argument("Invalid integer");

    return value;
}

struct Command
{
    virtual ~Command() = default;
    virtual string apply(string_view) = 0;
};

struct SetCommand : Command
{
    string m_Num;

    explicit SetCommand(const string_view num) : m_Num(num) {}

    string apply(string_view input) override {
        if (input == "0")
            return m_Num;
        return string(input) + m_Num;
    }
};

struct MultiplyCommand : Command
{
    int m_Num;

    explicit MultiplyCommand(const string_view num) : m_Num(parseInt(num)) {}

    string apply(const string_view input) override { return to_string(parseInt(input) * m_Num); }
};

struct DivideCommand : Command
{
    int m_Num;

    explicit DivideCommand(const string_view num) : m_Num(parseInt(num)) {}

    string apply(const string_view input) override { return to_string(parseInt(input) / m_Num); }
};

struct RewriteCommand : Command
{
    char m_From, m_To;

    explicit RewriteCommand(const char from, const char to) : m_From(from), m_To(to) {}

    string apply(const string_view input) override {
        auto result = string(input);
        ranges::replace(result, m_From, m_To);
        return result;
    }
};

struct OctCommand : Command
{

    string apply(const string_view input) override {
        int num = parseInt(input);
        return format("{:o}", num);
    }
};

struct BackCommand : Command
{

    string apply(const string_view input) override {
        if (input.size() == 1)
            return "0";

        auto result = input.substr(0, input.size() - 1);
        return string(result);
    }
};

unordered_set<string> nums;

void recurse(const int depth, const vector<unique_ptr<Command>>& commands, const string& num) {
    if (depth == 3) {
        nums.insert(num);
        return;
    }

    for (const auto& command : commands) {
        recurse(depth + 1, commands, command->apply(num));
    }
}

void recurseV2(const vector<unique_ptr<Command>>& commands, const string& num) {
    if (nums.contains(num))
        return;

    if (num.size() > 4) {
        return;
    }

    nums.insert(num);

    for (const auto& command : commands) {
        recurseV2(commands, command->apply(num));
    }
}

auto part1([[maybe_unused]] std::string_view input) -> aoc::Answer {
    vector<unique_ptr<Command>> commands;

    for (auto key : input | std::views::split(' ')) {
        auto sv = std::string_view(key);
        sv = sv.substr(1, sv.size() - 2);

        if (sv.size() == 1) {
            commands.push_back(make_unique<SetCommand>(sv));
        } else if (sv.starts_with('*')) {
            commands.push_back(make_unique<MultiplyCommand>(sv.substr(1)));
        } else if (sv.starts_with('/')) {
            commands.push_back(make_unique<DivideCommand>(sv.substr(1)));
        } else if (sv == "oct") {
            commands.push_back(make_unique<OctCommand>());
        } else if (sv == "bksp") {
            commands.push_back(make_unique<BackCommand>());
        } else if (sv.contains("->")) {
            commands.push_back(make_unique<RewriteCommand>(sv[0], sv[3]));
        }
    }

    nums.clear();
    recurse(0, commands, "0");

    return ranges::fold_left(nums | views::transform(parseInt), 0, plus {});
}

auto part2([[maybe_unused]] std::string_view input) -> aoc::Answer {
    vector<unique_ptr<Command>> commands;

    for (auto key : input | std::views::split(' ')) {
        auto sv = std::string_view(key);
        sv = sv.substr(1, sv.size() - 2);

        if (sv.size() == 1) {
            commands.push_back(make_unique<SetCommand>(sv));
        } else if (sv.starts_with('*')) {
            commands.push_back(make_unique<MultiplyCommand>(sv.substr(1)));
        } else if (sv.starts_with('/')) {
            commands.push_back(make_unique<DivideCommand>(sv.substr(1)));
        } else if (sv == "oct") {
            commands.push_back(make_unique<OctCommand>());
        } else if (sv == "bksp") {
            commands.push_back(make_unique<BackCommand>());
        } else if (sv.contains("->")) {
            commands.push_back(make_unique<RewriteCommand>(sv[0], sv[3]));
        }
    }

    nums.clear();
    recurseV2(commands, "0");

    return ranges::fold_left(nums | views::transform(parseInt), 0, plus {});
}

} // namespace

auto main(int argc, char** argv) -> int {
    return aoc::run(
        {
            .day = 5,
            .part1 = part1,
            .part2 = part2,
            .examples = {
                { .input = example, .part1 = 4268, .part2 = 35332647 },
            },
        },
        argc, argv);
}
