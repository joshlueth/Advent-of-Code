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
#include <set>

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

  std::queue<std::size_t> q;
  for (const auto& cc : corners) {
    q.push(cc);
  }
  std::unordered_map<std::size_t, std::size_t> times_found {};
  std::unordered_set<std::size_t> checked;

  // use BFS to see which node is reached at the same time from all four corners
  while (!q.empty()) {
    // pop the queue
    std::size_t to_check {q.front()};
    q.pop();

    // if we have already found the value, skip
    if (checked.find(to_check) != checked.end()) continue;

    // otherwise, insert the value into values that are found
    checked.insert(to_check);

    // go through the connections of the entry
    for (const auto& entry : conn[to_check]) {
      // if entry has been checked: skip 
      if (checked.find(entry) != checked.end()) continue;

      // add entry to queue
      if (times_found.find(entry)==times_found.end()) {
        q.push(entry);
      }

      // increment the number of times the entry was found
      times_found[entry]++;

      // if times_found is four, return answer
      if (times_found[entry] == 4) { 
        part1 = entry;
      };
    }
  }

  auto t4 {Clock::now()};

  struct ID {
    std::size_t id {};
    std::size_t dist {};
    std::size_t x {}, y {};
  };

  std::unordered_map<std::size_t, ID> ids;
  ids[1]    = ID{1, 0, 47, 30};
  ids[2]    = ID{2, 0, 29, 59};
  ids[3]    = ID{3, 0, 56, 35};
  ids[2026] = ID{2026, 0, 0, 0};

  // find the distance from 2026 to each point in L1
  std::queue<ID> qID;
  qID.push(ids[2026]);
  std::unordered_set<std::size_t> checkedID;
  while (!qID.empty()) {
    // pop queue
    ID to_check {qID.front()};
    qID.pop();

    // if we have already found the value, skip
    if (checkedID.find(to_check.id) != checkedID.end()) continue;

    // otherwise, insert the value into values that are found
    checkedID.insert(to_check.id);
    if (ids.find(to_check.id) != ids.end()) ids[to_check.id].dist = to_check.dist;

    // go through the connections of the entry
    for (const auto& entry : conn[to_check.id]) {
      // if entry has been checked: skip 
      if (checkedID.find(entry) != checkedID.end()) continue;

      // add entry to queue
      qID.push(ID{entry, to_check.dist+1});
    }

    bool found1 {checkedID.find(1) != checkedID.end()};
    bool found2 {checkedID.find(2) != checkedID.end()};
    bool found3 {checkedID.find(3) != checkedID.end()};
    if (found1 && found2 && found3) break;
  }

  // verify that the three given ids are not colinear
  int dx12 {ids[1].x-ids[2].x}, dy12 {ids[1].y-ids[2].y};
  int dx23 {ids[2].x-ids[3].x}, dy23 {ids[2].y-ids[3].y};

  if (dy12*dx23==dx12*dy23) {
    throw std::runtime_error("Cannot use method: three given points are not colinear");
  }

  // now, we have that
    // |dx1|+|dy1|=ids[1].dist
    // |dx2|+|dy2|=ids[2].dist
    // |dx3|+|dy3|=ids[3].dist

  // in general, the id lies upon the L1 circle intersection given by 
    // |x-x1| + |y-y1| = ids[1].dist
    // |x-x2| + |y-y2| = ids[2].dist
    // |x-x3| + |y-y3| = ids[3].dist

    // x = x1 +- (d1 - |y-y1|) = x2 +- (d2 - |y-y2|) = x3 +- (d3 - |y-y3|)

    // solve:
    // (-+ax)|y-ya| (+-bx)|y-yb| = xb-xa (+-bx) db (-+ax) da
    // (-+ax)|y-ya| (+-bx)|y-yb| = xb-xa (+-bx) db (-+ax) da
    // split y into four intervals...

  // Too many cases, whatever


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
