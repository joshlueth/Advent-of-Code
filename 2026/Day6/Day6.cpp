#include "Day6.hpp"

#include <stdexcept>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <string_view>
#include <chrono>
#include <ranges>
#include <unordered_map>
#include <charconv>
#include <vector>
#include <utility>
#include <queue>
#include <unordered_set>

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
  auto t3 {Clock::now()};
  auto t4 {Clock::now()};

  // thoughts: could recursively identify all outer entries (2, 3)
    // even better, could approach from two corners
  
  // what data structure is necessary here?
    // a map from node# -> connections
  // we know connections is maximally 4

  std::unordered_map<std::size_t, std::vector<std::size_t>> conn;
  for (std::string_view line : lines(input)) {
    std::size_t pos {line.find('-')};
    std::string_view base {line.substr(0,pos)};
    std::size_t base_num {};
    std::from_chars(base.begin(), base.end(), base_num);

    std::size_t comma_pos {pos};
    while (comma_pos != std::string::npos) {
      std::size_t new_comma_pos {line.find(',',comma_pos+1)};
      std::string_view Nconn {line.substr(comma_pos+1, new_comma_pos-comma_pos-1)};

      std::size_t conn_num {};
      std::from_chars(Nconn.begin(), Nconn.end(), conn_num);

      conn[base_num].push_back(conn_num);
      conn[conn_num].push_back(base_num);

      comma_pos = new_comma_pos;
    }
  }

  std::array<std::size_t,4> corners {};
  std::size_t idx {0};
  for (const auto& cc : conn) {
    if (cc.second.size() == 2) corners[idx++] = cc.first;
  }

  struct ID {
    std::size_t x {}, y {};
    std::vector<std::size_t> corner {};
    std::size_t corner_dist {}, center_dist {};
  };

  std::unordered_map<std::size_t, ID> ids;
  ids[1] = ID{47, 30};
  ids[2] = ID{29, 59};
  ids[3] = ID{56, 35};
  ids[2026] = ID{};

  struct From {
    std::size_t id;
    std::size_t fromCorner;
    std::size_t distance;
  };

  std::queue<From> q;
  for (const auto& cc : corners) {
    q.push(From{cc, cc, 0});
  }
  std::unordered_map<std::size_t, std::size_t> times_found {};
  std::unordered_set<std::size_t> checked;

  // use BFS to see which node is reached at the same time from all four corners
  while (!q.empty()) {
    // pop the queue
    From to_check {q.front()};
    q.pop();

    // run the ID check on the passed value
    if (ids.find(to_check.id) != ids.end()) {
      ID& eID {ids[to_check.id]};
      eID.corner.push_back(to_check.fromCorner);
      eID.corner_dist = to_check.distance;
    }

    // if we have already found the value, skip
    if (checked.find(to_check.id) != checked.end()) continue;

    // otherwise, insert the value into values that are found
    checked.insert(to_check.id);

    // go through the connections of the entry
    for (const auto& entry : conn[to_check.id]) {
      // if entry has been checked: skip 
      if (checked.find(entry) != checked.end()) continue;

      // add entry to queue (part 1 optimization: only if time_found.find(entry)==times_found.end())
      q.push(From{entry,to_check.fromCorner,to_check.distance+1});

      // increment the number of times the entry was found
      times_found[entry]++;

      // if times_found is four, return answer
      if (times_found[entry] == 4) { 
        part1 = entry;
        ids[0] = ID{};
        ids[0].corner_dist = to_check.distance+1;
        ids[0].center_dist = 0;
      };
    }
  }

  for (auto& id : ids) {
    if (id.first == 0) continue;
    // set distance from center
    id.second.center_dist = ids[0].corner_dist - id.second.corner_dist;

    // if distance from center is zero: set corner nodes to be all
    if (id.second.center_dist == 0) {
      id.second.corner.clear();
      for (const auto& cc : corners) id.second.corner.push_back(cc);
    }

    // if the first and second corners are the same: location is in a quadrant, reduce to one corner
    if (id.second.corner[0] == id.second.corner[1]) id.second.corner.pop_back();
  }

  // use geometry to get the coordinate of the third point

  // each corner has diagonals (represented by the corner distance:
  // 0 1 2 3 4 3 2 1 0
  // 1 2 3 4 5 4 3 2 1
  // 2 3 4 5 6 5 4 3 2
  // 3 4 5 6 7 6 5 4 3
  // 4 5 6 7 * 7 6 5 4
  // 3 4 5 6 7 6 5 4 3
  // 2 3 4 5 6 5 4 3 2
  // 1 2 3 4 5 4 3 2 1
  // 0 1 2 3 4 3 2 1 0

  // in this case the star is 8

  // we are given the distance from the corner of each entry: this is the diagonal the entry is on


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
