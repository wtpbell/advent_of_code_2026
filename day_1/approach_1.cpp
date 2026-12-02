#include <fstream>
#include <unordered_map>
#include <array>
#include <utility>
#include <string>
#include <iostream>

std::unordered_map<int, int> readAndStoreInput(const std::string& file)
{
    std::ifstream infile(file);
    std::unordered_map<int, int> input;
    int num;

    while (infile >> num)
    {
        input[num]++;
    }

    return input;
}

std::array<std::pair<int, int>, 3> top3(const std::unordered_map<int, int>& input)
{
	std::array<std::pair<int, int>, 3> top3Nums{};

	for (const auto& [id, freq] : input)
	{
		for (size_t i = 0; i < top3Nums.size(); ++i)
		{
			if (freq > top3Nums[i].second)
			{
				for (size_t j = top3Nums.size() - 1; j > i; --j)
					top3Nums[j] = top3Nums[j-1];
				top3Nums[i] = std::make_pair(id, freq);
                break;
			}
		}
	}

	return top3Nums;
}

int main()
{
	long long answer = 1;
	const auto input = readAndStoreInput("input.csv");
	const auto top3Array = top3(input);

	for (const auto& [id, freq] : top3Array)
	{
		answer *= id;
	}
	std::cout << "answer: " << answer << '\n';
    return 0;
}
