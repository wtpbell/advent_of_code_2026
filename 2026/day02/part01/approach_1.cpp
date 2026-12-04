#include <string>
#include <fstream>
#include <iostream>

size_t calculator(const std::string& color_pattern, const std::string& file)
{
    size_t total_distance = 0;
    size_t current_index = 0;

    std::ifstream infile(file);
    std::string robot_program;

    while (infile >> robot_program)
    {
        for (const char& instruction : robot_program)
        {
            for (size_t target = 0; target < color_pattern.size(); target++)
            {
                if (color_pattern[target] == instruction)
                {
                    size_t distance = (target + color_pattern.size() - current_index) % color_pattern.size();

                    if (distance == 0)
                        distance = color_pattern.size();

                    total_distance += distance;
                    current_index = target;
                    break;
                }
            }
        }
    }
    return total_distance;
}

int main()
{
    std::string color_pattern = "roygbv";
    std::string file = "input.csv";

    std::cout << "total_distance: " << calculator(color_pattern, file) << "\n";
}
