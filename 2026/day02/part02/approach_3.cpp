#include <string>
#include <fstream>
#include <iostream>
#include <stdexcept>

size_t calculator(const std::string& color_pattern, const std::string& file)
{
    std::ifstream infile(file);

    if (!infile.is_open())
        throw std::runtime_error("Cannot open file: " + file);

    size_t total_count = 0;
    size_t max_penalty = 0;

    char input_color;

    while (infile >> input_color)
    {
        size_t index = color_pattern.find(input_color);

        if (index == std::string::npos)
            continue;

        size_t penalty = (color_pattern.size() - index) % color_pattern.size();

        if (penalty > max_penalty)
            max_penalty = penalty;

        total_count++;
    }
	// D = 6N - pfinal (telescoping sum)
    return total_count * color_pattern.size() - max_penalty;
}


int main()
{
    std::string color_pattern = "roygbv";
    std::string file = "input.csv";

    std::cout << "Result: " << calculator(color_pattern, file) << "\n";
}
