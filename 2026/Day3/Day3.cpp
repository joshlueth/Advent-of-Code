#include "Day3.hpp"

#include <stdexcept>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <string_view>
#include <chrono>
#include <ranges>

// using Clock = std::chrono::high_resolution_clock;
using Clock = std::chrono::steady_clock;

template <class D>
auto us(D time) {
  return std::chrono::duration_cast<std::chrono::microseconds>(time).count();
}

// read in a file to a string
std::string readFile(const std::filesystem::path& path) {
  // text mode: \r\n -> \n on Windows; ate puts read position at file end
  std::ifstream f(path, std::ios::ate);

  // if file doesn't exist, throw error
  if (!f) throw std::runtime_error("Can't open file: " + path.string());

  // raw disk size is the upperbound
  std::string data(static_cast<std::size_t>(f.tellg()), '\0');

  // move read pointer to file beginning, read all characters (may be fewer than asked for)
  f.seekg(0);
  f.read(data.data(), static_cast<std::streamsize>(data.size()));

  // resize string to what was actually read
  data.resize(static_cast<std::size_t>(f.gcount()));
  return data;
}

// Lazily splits s into lines (without '\n' or '\r'). Works with or without a trailing newline.
auto lines(std::string_view s) {
  // avoid extra empty lines at the end
  if (s.ends_with('\n') || s.ends_with('\r')) s.remove_suffix(1);

  return s | std::views::split('\n') | std::views::transform([](auto r) {
           std::string_view line(r.begin(), r.end());
           if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
           return line;
         });
}

int main(int argc, char* argv[])
{
  std::string fileparent {".."};
  std::string filename {"input"};
  std::string fileextension {"txt"};

  // argc is the number of command line arguments
  // argv is the value of command line arguments
    // currently accept argc==1 (no additional) or argc==2 (1 additional, filename w/ no .txt)
  if (argc==2) {
    filename = argv[1];
  } else if (argc>2) {
    std::cerr << "\n";
    std::cerr << "Received " << argc-1 << " additional command line arguments" << "\n\n";
    std::cerr << "Only accepts up to 1 additional argument:" << "\n";
    std::cerr << "Input filename (default '" << filename << "') "
              << "with default extension '" << fileextension << "' "
              << "and default parent directory '" << fileparent << "'\n\n";
    throw std::runtime_error("Incorrect command line arguments");
  }

  std::filesystem::path filepath {(std::filesystem::path(fileparent) / filename)};
  if (!filepath.has_extension()) filepath.replace_extension(fileextension);

	auto t1 {Clock::now()};

  std::string input {readFile(filepath)};
  std::size_t part1{0}, part2{0};

	auto t2 {Clock::now()};

  int length {0};
  std::string stacked_map {};
  for (std::string_view line : lines(input)) {
    int sz {static_cast<int>(line.size())};
    if (length==0) length = sz;
    else if (length!=sz) throw std::runtime_error("Not a square grid");
    stacked_map += line;
  }
  int height {static_cast<int>(stacked_map.size())/length};

  auto map = [&stacked_map, &length](int r, int c) -> char {
    return stacked_map[static_cast<std::size_t>(r*length + c)];
  };

  auto t3 {Clock::now()};
  auto t4 {Clock::now()};

  // loop over all map entries
  for (int rr {0}; rr<height; ++rr) {
    for (int cc {0}; cc<length; ++cc) {
      // get current character
      char rc {map(rr,cc)};
      // if not a tree, continue
      if (rc != '#') continue;

      // for general square
      //    1
      //        2 
      //  3    
      //      4   

      // 1->2 is (dr, dc)
      // to make a square, 1->3 == 2->4
      // which is (dc, -dr)

      // we note 0<=r1<=r2 < r3<=r4
      // and     c3<=c1 < c4<=c2<length

      // so for validity, we need to have r4<length, 0<=c3
      
      // from above, r4 = r2+dc = r2+c2-c1 < length
      // and c3 = c1-dr = c1-r2+r1 >= 0

      // so r2<cc+rr+1
      // and c2<length-r2+c1

      // if a tree, go to all valid entries with a >col and >=row

      // got to all valid row entries
      for (int r2 {rr}; r2<std::min(height,cc+rr+1); ++r2) {

        // row change
        int dr {r2-rr};

        // go to all valid column entries
        for (int c2 {cc+1}; c2<std::min(length,height+cc-r2); ++c2) {
          // if this entry is a tree
          if (map(r2,c2) == '#') {
            int dc {c2-cc};
            int r3 {rr+dc};
            int c3 {cc-dr};
            int r4 {r2+dc};
            int c4 {c2-dr};

            // check to see if a square can be completed
            if (map(r3,c3)=='#' && map(r4,c4)=='#') {
              ++part2;
              if (r2==rr) ++part1;
            }

          }
        }

      }

    }
  }

  auto t5 {Clock::now()};

	std::cout << "Program took, in microseconds:" << "\n";
	std::cout << "  Total Time:               " << us(t5-t1) << "\n";
	std::cout << "  Reading in Input File:    " << us(t2-t1) << "\n";
  std::cout << "  Total Time In Problem:    " << us(t5-t2) << "\n";
  std::cout << "  Parsing:                  " << us(t3-t2) << "\n";
	std::cout << "  Problem Solving (Part 1): " << us(t4-t3) << "\n";
	std::cout << "  Problem Solving (Part 2): " << us(t5-t4) << "\n";

  std::cout << "\n";
  std::cout << "Part 1: " << part1 << "\n";
  std::cout << "Part 2: " << part2 << "\n";

	return 0;
}
