#include <string>
#include <fstream>
#include <iostream>
#include <array>

std::array<size_t, 6> count_colors(const std::string& color_pattern, const std::string& file)
{
    std::array<size_t, 6> color_counts {};
    std::ifstream infile(file);
    char input_color;

    while (infile >> input_color)
    {
        size_t index = color_pattern.find(input_color);

        if (index != std::string::npos)
            color_counts[index]++;
    }

    return color_counts;
}

size_t calculate_distance(size_t current_index, size_t target_index, size_t cycle_size)
{
    size_t distance = (target_index + cycle_size - current_index) % cycle_size;

    if (distance == 0)
        distance = cycle_size;

    return distance;
}

size_t calculator(const std::string& color_pattern, const std::string& file)
{
    std::array<size_t, 6> color_counts = count_colors(color_pattern, file);
	std::array<size_t, 6> priority = {0, 5, 4, 3, 2, 1};

    size_t total_distance = 0;
    size_t current_index = 0;

    for(size_t target_index : priority)
	{
		if(color_counts[target_index] == 0)
			continue;
		size_t distance = calculate_distance(current_index, target_index, color_pattern.size());
		total_distance += distance;
		total_distance += (color_counts[target_index] - 1) * color_pattern.size();
		current_index = target_index;
	}
    return total_distance;
}

int main()
{
    std::string color_pattern = "roygbv";
    std::string file = "input.csv";

    std::cout << "Result: " << calculator(color_pattern, file) << "\n";
}
