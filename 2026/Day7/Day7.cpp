#include "Day7.hpp"

#include <stdexcept>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <string_view>
#include <chrono>
#include <ranges>
#include <unordered_map>
#include <cstdint>
#include <utility>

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

  struct Loc {
    bool has_coord{};
    std::int64_t x{}, y{};
    bool between{};
    std::string A{}, B{};
    std::int64_t dx{}, dy{};
  };

  std::unordered_map<std::string, Loc> locations;

  for (std::string_view line : lines(input)) {
    auto split_view = line | std::views::split(' ') | std::views::transform([&](auto&& r) { return std::string_view(r.begin(), r.end()); });
    std::vector<std::string> tokens(split_view.begin(), split_view.end());

    // given coordinates
    if (tokens[2]=="at") {
      std::size_t comma_pos {tokens[3].find(',')};
      locations[tokens[0]] = Loc{
        true,
        std::stoll(tokens[3].substr(0,comma_pos)),
        std::stoll(tokens[3].substr(comma_pos+1,tokens[3].size()-(comma_pos+1)))
      };
    }
    else if (tokens[2]=="between") {
      locations[tokens[0]] = Loc{
        false, 0, 0,
        true, tokens[3], tokens[5]
      };
    }
    else {
      std::size_t comma_pos {tokens[2].find(',')};
      locations[tokens[0]] = Loc{
        false, 0, 0, false,
        tokens[4], "",
        std::stoll(tokens[2].substr(0,comma_pos)),
        std::stoll(tokens[2].substr(comma_pos+1,tokens[2].size()-(comma_pos+1)))
      };
    }
  }

  /*
  for (const auto& loc : locations) {
    Loc ll = loc.second;
    std::cout << loc.first << " " << ll.has_coord << " " << ll.x << " " << ll.y << " " << ll.between << " " << ll.A << " " << ll.B << " " << ll.dx << " " << ll.dy << "\n";
  }
  */

  auto t3 {Clock::now()};

  auto getCoords = [&](auto& self, std::string find) -> std::pair<std::int64_t, std::int64_t> {
    Loc& loc {locations[find]};

    if (loc.has_coord) {
      return std::make_pair(loc.x, loc.y);
    }
    else if (!loc.between) {
      auto [px, py] = self(self, loc.A);
      return std::make_pair(px+loc.dx, py+loc.dy);
    }
    // else
    auto [Ax, Ay] = self(self, loc.A);
    auto [Bx, By] = self(self, loc.B);
    return std::make_pair((Ax+Bx)/2,(Ay+By)/2);
  };

  auto [a,b] = getCoords(getCoords, "SHOVEL");
  std::string part1 = std::to_string(a)+","+std::to_string(b);

  auto t4 {Clock::now()};

  // Doesn't work:
    // First, X is between two coordinates that don't otherwise exist
    // CD is also between the two coordinates, so X is CD
    // additionally, CD is related to another coordinate: so it has multiple entries!

  // Need to
    // A) fix input parsing
      // create Loc "equal" category
      // add hashmap to map "between" to "node_between" (hash the alphabetical contraction of the two nodes)
      // allow for an entry in the hashmap to already exist
    // B) adjust algorithm
      // ensure that between is always even - then the other two options should always be integers
      // adjust algorithm to update Loc after 
  auto [c,d] = getCoords(getCoords, "X");
  std::string part2 = std::to_string(c)+","+std::to_string(d);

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
