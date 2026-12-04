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
        for (char target_color : robot_program)
        {
            size_t target_index = color_pattern.find(target_color);
            size_t distance = (target_index + color_pattern.size() - current_index) % color_pattern.size();

            if (distance == 0)
                distance = color_pattern.size();
            total_distance += distance;
            current_index = target_index;
        }
    }
    return total_distance;
}

int main()
{
    std::string color_pattern = "roygbv";
    std::string file = "input.csv";

    std::cout << "Result: " << calculator(color_pattern, file) << "\n";
}
