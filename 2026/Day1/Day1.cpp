#include <fstream>
#include <iostream>
#include <string>
#include <chrono>
#include <unordered_map>
#include <array>
#include <cstddef>
#include <utility>
#include <limits>

int main(int argc, char* argv[])
{

// argc is the number of command line arguments
// argv is the value of command line arguments
// currently accept argc==1 (no additional) or argc==2 (1 additional, filename w/ no .txt)

  std::string fileName {"input.txt"}, extensionDefault {".txt"};
  if (argc<=1) {
  } else if (argc==2) {
    fileName = argv[1];
    if (fileName.find('.')==std::string::npos) {
      fileName += extensionDefault;
    } 
  } else {
    std::cerr << "Received " << argc-1 << " additional command line arguments" << "\n";
    std::cerr << "Only accepts up to 1 additional argument:" << "\n";
    std::cerr << "  input filename (default \"" << fileName << "\", extension defaults to \"" << extensionDefault << "\")" << "\n";
  }

	auto t1 {std::chrono::high_resolution_clock::now()};

	std::ifstream inputFile {"../"+fileName};
	if (!inputFile)
	{
		std::cerr << "Input file \"" << fileName << "\" could not be opened\n";
		return 1;
	}

	std::string inputStr {};
  std::size_t part1{0}, part2{0};

  std::unordered_map<std::size_t, std::size_t> hashmap;

	while (std::getline(inputFile,inputStr))
	{
    hashmap[std::stoull(inputStr)] += 1;
	}

	inputFile.close();

	auto t2 {std::chrono::high_resolution_clock::now()};

  constexpr std::size_t topN {3};

  std::array<std::pair<std::size_t, std::size_t>,topN> high_pairs;
  for (const auto& entry : hashmap) {
    if (entry.second<high_pairs[topN-1].second) continue;

    std::size_t idx {topN-1};
    while(idx>0 && entry.second>high_pairs[idx-1].second)
    {
      high_pairs[idx] = high_pairs[idx-1];
      --idx;
    }
    high_pairs[idx] = entry;
  }

  part1 = 1;
  for (std::size_t nn {0}; nn<topN; ++nn) {
    part1 *= high_pairs[nn].first;
  }

  auto t3 {std::chrono::high_resolution_clock::now()};

  std::array<std::pair<std::size_t, std::size_t>,topN> low_pairs;
  low_pairs.fill({0, std::numeric_limits<std::size_t>::max()});
  for (const auto& entry : hashmap) {
    if (entry.second>low_pairs[topN-1].second) continue;

    std::size_t idx {topN-1};
    while(idx>0 && entry.second<low_pairs[idx-1].second)
    {
      low_pairs[idx] = low_pairs[idx-1];
      --idx;
    }
    low_pairs[idx] = entry;
  }

  part2 = 1;
  for (std::size_t nn {0}; nn<topN; ++nn) {
    part2 *= low_pairs[nn].first;
  }

  auto t4 {std::chrono::high_resolution_clock::now()};

	std::cout << "Program took, in microseconds:" << "\n";
	std::cout << "  Total Time:               " << std::chrono::duration_cast<std::chrono::microseconds>(t4-t1).count() << "\n";
	std::cout << "  Reading in Input File:    " << std::chrono::duration_cast<std::chrono::microseconds>(t2-t1).count() << "\n";
	std::cout << "  Problem Solving (Part 1): " << std::chrono::duration_cast<std::chrono::microseconds>(t3-t2).count() << "\n";
	std::cout << "  Problem Solving (Part 2): " << std::chrono::duration_cast<std::chrono::microseconds>(t4-t3).count() << "\n";

  std::cout << "\nPart 1: " << part1 << "\n";
  std::cout << "Part 2: " << part2 << "\n";

	return 0;
}
