
#include <print>
#include <string>
#include <vector>

#include <fmt/format.h>

int main()
{
    const std::string name = "C++23";

    const std::vector<int> numbers{1, 2, 3, 4, 5};

    std::println("Hello, {}!", name);

    for (const auto number : numbers)
    {
        std::println("Number: {}", number);
    }

    std::println("Formatted message: {}",
                 fmt::format("Welcome to {}", name));

    return 0;
}
