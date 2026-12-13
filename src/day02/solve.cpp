#include "solve.h"

#include <iostream>
#include <map>
#include <string>

namespace day02
{
    static int map_to_int(char c)
    {
        const std::string chars = "roygbv";
        return chars.find(c);
    }

    static int non_negative_mod(int x, int modulo)
    {
        return (x % modulo + modulo) % modulo;
    }

    Solver::Solution Day02Solver::part1(std::string_view input)
    {
        const int mod = 6;
        int current_position = 0;
        int distance = 0;
        for (const char c : input)
        {
            const int target = map_to_int(c);
            if (target == -1)
            {
                continue;
            }
            int moved  = non_negative_mod(target - current_position, mod);
            if (moved == 0)
            {
                // Moving e.g. from r to r is 6 steps, not 0
                moved = 6;
            }
            // std::cout << "Moving from " << current_position << " to " << target << ", dist+=" << moved << std::endl;
            distance += moved;
            current_position = target;
        }
        return distance;
    }

    Solver::Solution Day02Solver::part2(std::string_view input)
    {
        // To maximize distance traveled, we count occurrences of each color. Start by using up everything of r
        // which moves 6 every time, then next we try v until there's none left, then b, etc. till o.
        // NB: my input doesn't contain any green, so we need to take care of that as well
        std::map<int, int> frequencies;
        for (const char c : input)
        {
            const int instruction = map_to_int(c);
            if (instruction == -1)
            {
                continue;
            }
            frequencies[instruction]++;
        }
        int distance = 6;  // Start at 6 to account for lack of initial transition. ASSUMPTION: input always contains r
        int last_instruction = 0;
        for (int instruction : {0, 5, 4, 3, 2, 1})
        {
            if (frequencies[instruction] == 0)
            {
                continue;
            }
            // Count transition from last to the current instruction (at start it's 0 -> 0, so that gives 0 as required)
            int transition_dist = non_negative_mod(instruction - last_instruction, 6);

            // Now add the number of times this instruction appears, -1 to account for the transition
            int repeated_dist = 6*(frequencies[instruction] - 1);

            // std::cout << "Executing " << instruction << " transitioning from " << last_instruction << " moves " << transition_dist << " and repeating then moves " << repeated_dist << "" << std::endl;
            distance += transition_dist + repeated_dist;
            last_instruction = instruction;
        }
        return distance;
    }
}
