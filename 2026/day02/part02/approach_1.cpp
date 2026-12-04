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

size_t find_best_target(const std::array<size_t, 6>& color_counts, size_t current_index)
{
    size_t max_distance = 0;
    size_t best_target_index = std::string::npos;

    for (size_t i = 0; i < color_counts.size(); ++i)
    {
        if (color_counts[i] == 0)
            continue;

        size_t distance = calculate_distance(current_index, i, color_counts.size());

        if (distance > max_distance)
        {
            max_distance = distance;
            best_target_index = i;
        }
    }

    return best_target_index;
}

size_t calculator(const std::string& color_pattern, const std::string& file)
{
    std::array<size_t, 6> color_counts = count_colors(color_pattern, file);

    size_t total_distance = 0;
    size_t current_index = 0;

    while (true)
    {
        size_t best_target_index = find_best_target(color_counts, current_index);

        if (best_target_index == std::string::npos)
            break;

        size_t distance = calculate_distance(current_index, best_target_index, color_counts.size());

        total_distance += distance;
		total_distance += (color_counts[best_target_index] - 1) * color_counts.size();
        current_index = best_target_index;
        color_counts[best_target_index] = 0;
    }

    return total_distance;
}

int main()
{
    std::string color_pattern = "roygbv";
    std::string file = "input.csv";

    std::cout << "Result: " << calculator(color_pattern, file) << "\n";
}
