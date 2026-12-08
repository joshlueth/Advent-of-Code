#include "Day8.hpp"

#include <stdexcept>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <string_view>
#include <chrono>
#include <ranges>
#include <unordered_map>
#include <cmath>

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

	auto t2 {Clock::now()};

  std::size_t start, length;
  std::string seed {};
  for (std::string_view line : lines(input)) {
    seed += std::string(line);
  }

  std::size_t colon1, colon2, colon3, P1, P2;
  colon1 = seed.find(':');
  colon2 = seed.find(':',colon1+1);
  colon3 = seed.find(':',colon2+1);
  P1 = seed.find('P');
  P2 = seed.find('P',P1+1);

  start = std::stoull(seed.substr(colon2+2,P2-(colon2+2)));
  length = std::stoull(seed.substr(colon3+2));
  seed = seed.substr(colon1+2,P1-(colon1+2));

  auto t3 {Clock::now()};

  std::string password1 {seed};
  std::size_t step {1};
  while (password1.size()<start+length) {
    for (std::size_t ch {2*(step-1)}; ch>=step; --ch) {
      password1 += password1[ch];
    }
    password1 += password1[step-1];
    ++step;
  }

  std::string part1 {password1.substr(start-1, length)};

  auto t4 {Clock::now()};

  std::size_t start_adjust {static_cast<std::size_t>(1e14)};
  std::size_t new_start {start + start_adjust};

  // assume everything is one-indexed
  // length: N, N+1, N+1+2, N+1+2+3, etc.
  // length after step S: L = N + (S+1)S/2
  // character at X: find string reflection
    // solve quadratic: S^2 + S + 2N - 2X = 0
    // gives real valued S = -1/2 + sqrt(1/4 - 2N + 2X)
    // take ceiling to get how many steps are necessary
  // compute step position, SP = N+S(S+1)/2 - X
  // this comes from position P = S+SP
  // if P<N, return seed[P]. otherwise return findChar(P)


  std::unordered_map<std::size_t, char> str;
  for (std::size_t cc {0}; cc<seed.size(); ++cc) {
    str[cc+1] = seed[cc];
  }
  std::size_t N {seed.size()};
  auto findChar = [&](auto& self, std::size_t X) {
    if (str.find(X)!=str.end()) {
      return str[X];
    }
    std::size_t S {static_cast<std::size_t>(std::ceil(-0.5 + std::sqrt(0.25+2.0*static_cast<double>(X-N))))};
    std::size_t P {S+N+(S*(S+1))/2-X};
    char ch {self(self,P)};
    str[X] = ch;
    return ch;
  };

  std::string part2 {};
  for (std::size_t ll {new_start}; ll<new_start+length; ++ll) {
    part2 += findChar(findChar, ll);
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
