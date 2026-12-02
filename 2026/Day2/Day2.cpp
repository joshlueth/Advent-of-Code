#include <fstream>
#include <iostream>
#include <string>
#include <chrono>
#include <unordered_map>
#include <array>
#include <cstddef>
#include <utility>
#include <limits>
#include <cstdint>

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

  std::size_t part1{0}, part2{0};

  std::string instructions {};

  std::getline(inputFile, instructions);

	inputFile.close();

	auto t2 {std::chrono::high_resolution_clock::now()};

  std::size_t location {0};
  constexpr std::size_t sz {6};
  constexpr std::array<char, sz> waypoints {'r','o','y','g','b','v'};
  std::size_t wp_min {6};

  auto wp_dist = [&](char wp) {
    std::size_t dist {0};
    for (std::size_t dd {0}; dd<sz; ++dd) if (waypoints[dd]==wp) { dist = dd; break; }
    return dist;
  };

  for (char c : instructions) {
    std::size_t wp {wp_dist(c)};
    if (wp>0) { wp_min = std::min(wp_min, wp); }
    std::size_t dist {wp>location ? wp-location : wp-location+sz};
    part1 += dist;
    location = wp;
  }

  part2 = sz*instructions.size() - (sz-wp_min);

  auto t3 {std::chrono::high_resolution_clock::now()};

	std::cout << "Program took, in microseconds:" << "\n";
	std::cout << "  Total Time:                 " << std::chrono::duration_cast<std::chrono::microseconds>(t3-t1).count() << "\n";
	std::cout << "  Reading in Input File:      " << std::chrono::duration_cast<std::chrono::microseconds>(t2-t1).count() << "\n";
	std::cout << "  Problem Solving (Part 1+2): " << std::chrono::duration_cast<std::chrono::microseconds>(t3-t2).count() << "\n";

  std::cout << "\nPart 1: " << part1 << "\n";
  std::cout << "Part 2: " << part2 << "\n";

	return 0;
}
