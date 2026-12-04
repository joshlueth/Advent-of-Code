#include "Day4.hpp"

#include <stdexcept>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <string_view>
#include <chrono>
#include <ranges>
#include <unordered_map>

// using Clock = std::chrono::high_resolution_clock;
using Clock = std::chrono::steady_clock;

template <class D>
auto us(D time) {
  return std::chrono::duration_cast<std::chrono::microseconds>(time).count();
}

std::size_t Ninstructions(std::string_view);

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
  auto t3 {Clock::now()};

  std::string long_line {};
 
  for (std::string_view line : lines(input)) {
    part1 += Ninstructions(line);
    long_line += line;
  }

  auto t4 {Clock::now()};

  part2 = Ninstructions(long_line);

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

std::size_t Ninstructions(std::string_view line)
{
  // given a (c_char, c_pos) pair
  // for an instruction set of length N with (i_char, i_pos) pairs
  // we must have c_char==i_char for i_pos==c_pos%N

  // therefore what we need to do is verify for a given N that there are no c_pos modulo collisions

  std::unordered_map<std::size_t,char> pos;
  
  // greedy algorithm for line lengths
  for (std::size_t len {1}; len<line.size(); ++len) {
    pos.clear();
    bool valid_len {true};

    // iterate over line
    for (std::size_t c_pos {0}; c_pos<line.size(); ++c_pos) {
      // get character
      char c_char {line[c_pos]};
      // if character can be anything, continue;
      if (c_char == '?') continue;

      // get instruction position
      std::size_t i_pos {c_pos % len};
      // check if instruction position is listed
      auto it {pos.find(i_pos)};

      // if not listed
      if (it==pos.end()) {
        // enforce instruction position
        pos[i_pos] = line[c_pos];
      }
      // otherwise if listed
      else {
        // if instruction position is greater
        if (it->second != line[c_pos]) {
          valid_len = false;
          break;
        }
      }
    }

    if (valid_len) return len;
  }

  return line.size();
}