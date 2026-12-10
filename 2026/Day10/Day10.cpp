#include "Day10.hpp"

#include <stdexcept>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <string_view>
#include <chrono>
#include <ranges>
#include <vector>
#include <unordered_map>
#include <queue>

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

  std::vector<std::string> maps;
  std::vector<std::size_t> lengths, heights;
  maps.push_back(""); lengths.push_back(0); heights.push_back(0);
  for (std::string_view line : lines(input)) {
    if (line.size() == 0) {
      maps.push_back("");
      lengths.push_back(0); heights.push_back(0);
    }
    if (lengths.back() == 0) lengths.back() = line.size();
    else if (lengths.back() != line.size()) throw std::runtime_error("Not a grid");

    ++heights.back();

    maps.back() += line;
  }

  auto access = [&](std::size_t i, std::size_t r, std::size_t c) -> char {
    return maps[i][r*lengths[i]+c];
  };
  auto toRC = [&](std::size_t i, std::size_t pos) -> std::array<std::size_t,2> {
    return {pos/lengths[i], pos%lengths[i]};
  };
  auto toPos = [&](std::size_t i, std::size_t r, std::size_t c) -> std::size_t {
    return r*lengths[i]+c;
  };

  auto t3 {Clock::now()};

  struct Dist {
    int ID;
    std::size_t distance;
  };
  struct Robot {
    std::vector<Dist> dist;
  };
  struct Shelter {
    std::vector<Dist> dist;
  };

  auto DFS = [&](std::size_t i, std::size_t pos) {
    std::vector<int> dist (maps[i].size(),-1);
    std::queue<Dist> toVisit {};
    toVisit.push(Dist{pos,0});
    std::size_t dx {1}, dy {lengths[i]};
    while (!toVisit.empty()) {
      Dist visit {toVisit.front()};
      toVisit.pop();
      if (visit.ID<0 || visit.ID>=dist.size()) continue;
      if (dist[visit.ID] != -1) continue;
      if (maps[i][visit.ID] == '#') continue;

      dist[visit.ID] = visit.distance;
      for (int i : {-1,1}) {
        toVisit.push(Dist{visit.ID+i*dx,visit.distance+1});
        toVisit.push(Dist{visit.ID+i*dy,visit.distance+1});
      }
    }

    return dist;
  };

  // for each map
  part1 = 1;
  for (std::size_t mm {0}; mm<maps.size(); ++mm) {
    // catalogue all robots, shelters
    std::unordered_map<std::size_t,Robot> robots;
    std::unordered_map<std::size_t,Shelter> shelters;
    std::string& cmap {maps[mm]};

    for (std::size_t ch {0}; ch<cmap.size(); ++ch) {
      if (cmap[ch]=='@') robots[ch] = {};
      else if (cmap[ch]=='S') shelters[ch] = {};
    }

    // path each shelter to each robot, other shelters
    for (auto& ss : shelters) {
      std::vector<int> computedDist {DFS(mm, ss.first)};
      for (const auto& toS : shelters) {
        if (computedDist[toS.first]>0) ss.second.dist.push_back(Dist{toS.first, computedDist[toS.first]});
      }
      for (const auto& toR : robots) {
        if (computedDist[toR.first]>0) {
          ss.second.dist.push_back(Dist{toR.first, computedDist[toR.first]});
          robots[toR.first].dist.push_back(Dist{ss.first, computedDist[toR.first]});
        }
      }
    }

    std::size_t totalInstructions {0};
    for (const auto& rr : robots) {
      totalInstructions += rr.second.dist[0].distance;
      if (rr.second.dist.size()!=1) { std::cerr << "More than one shelter to reach...\n"; }
    }
    part1 *= totalInstructions;
  }

  auto t4 {Clock::now()};

  // run broadcast mode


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
