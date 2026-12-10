#include "Day9.hpp"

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

  std::string map {""};
  std::size_t length {0};
  std::size_t height {0};
  for (std::string_view line : lines(input)) {
    map += line;
    if (length==0) length = line.size();
    else if (length!=line.size()) throw std::runtime_error("Not a grid");
    ++height;
  }

  auto ch = [&](std::size_t r, std::size_t c) -> char& {
    return map[r*length + c];
  };

  auto t3 {Clock::now()};

  auto check_bottom = [&](std::size_t r, std::size_t c) {
    if (r+1==height) return 0;
    char bot_ch {ch(r+1,c)};
    if (bot_ch == '.') return 1;
    if (bot_ch == '|' || bot_ch == 'L' || bot_ch == 'J') return 2;
    return 0;
  };
  auto check_top = [&](std::size_t r, std::size_t c) {
    if (r==0) return 0;
    char top_ch {ch(r-1,c)};
    if (top_ch == '.') return 1;
    if (top_ch == '|' || top_ch == '7' || top_ch == 'F') return 2;
    return 0;
  };
  auto check_left = [&](std::size_t r, std::size_t c) {
    if (c==0) return 0;
    char left_ch {ch(r,c-1)};
    if (left_ch == '.') return 1;
    if (left_ch == '-' || left_ch == 'L' || left_ch == 'F') return 2;
    return 0;
  };
  auto check_right = [&](std::size_t r, std::size_t c) {
    if (c+1==length) return 0;
    char right_ch {ch(r,c+1)};
    if (right_ch == '.') return 1;
    if (right_ch == '-' || right_ch == 'J' || right_ch == '7') return 2;
    return 0;
  };

  auto replaceChar = [&](std::size_t r, std::size_t c) {
    char map_ch {ch(r,c)};
    if (map_ch=='.') {
      int B {check_bottom(r,c)};
      int T {check_top(r,c)};
      int L {check_left(r,c)};
      int R {check_right(r,c)};
      int sure  = (B==2) + (T==2) + (L==2) + (R==2);
      int maybe = (B==1) + (T==1) + (L==1) + (R==1);

      bool bb, tt, ll, rr;
      if (sure==2) { bb = (B==2); tt = (T==2); ll = (L==2); rr = (R==2); }
      else if (sure+maybe==2) { bb = B>0; tt = T>0; ll = L>0; rr = R>0; }
      else { return false; }

      if (bb) {
        if (ll)         ch(r,c) = '7';
        else if (rr)    ch(r,c) = 'F';
        else if (tt)    ch(r,c) = '|';
      }
      else if (tt) {
        if (ll)         ch(r,c) = 'J';
        else if (rr)    ch(r,c) = 'L';
      }
      else if (rr && ll) ch(r,c) = '-';
      return true;
    }
    return false;
  };

  /*
  std::cout << length << " " << height << "\n";
  for (std::size_t row {0}; row<height; ++row) {
    for (std::size_t col {0}; col<length; ++col) {
      std::cout << ch(row,col) << " ";
    }
    std::cout << "\n";
  }
  */

  bool hasChanged {true};
  while (hasChanged) {
    hasChanged = false;
    std::cout << "NEW LOOP:\n";
    for (std::size_t row {0}; row<height; ++row) {
      for (std::size_t col {0}; col<length; ++col) {
        bool didReplacement {replaceChar(row,col)};
        hasChanged = hasChanged || didReplacement ;
      }
    }
  }


  std::unordered_map<char,std::size_t> cost {
    {'.',0},
    {'#',0},
    {'|',2},
    {'-',3},
    {'F',5},
    {'7',7},
    {'L',11},
    {'J',13}
  };

  for (std::size_t row {0}; row<height; ++row) {
    for (std::size_t col {0}; col<length; ++col) {
      std::size_t fac {1 + row + col*1000};
      part1 += fac * cost[ch(row,col)];
    }
  }

  auto t4 {Clock::now()};

  // part 2: how to complete a hamiltonian circuit for the maze

  for (std::size_t row {0}; row<height; ++row) {
    for (std::size_t col {0}; col<length; ++col) {
      std::size_t fac {1 + row + col*1000};
      part2 += fac * cost[ch(row,col)];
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
