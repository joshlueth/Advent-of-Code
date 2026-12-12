#include "Day12.hpp"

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

  struct Room {
    char name;
    std::string mundane, recursive;
    std::size_t m_height {0}, m_length {0}, r_height {0}, r_length {0};

    void clear() {
      name = '\0';
      mundane = ""; recursive = "";
      m_height = 0; m_length = 0; r_height = 0; r_length = 0;
    }

    char mapM(std::size_t r, std::size_t c) {
      return mundane[r*m_length + c];
    }
    char mapR(std::size_t r, std::size_t c) {
      return recursive[r*r_length + c];
    }
  };

  std::unordered_map<char,Room> rooms;
  char current_room_name {'\0'};
  Room current_room {};
  bool mundane_recursive {true}; // start with mundane, switch on empty lines
  for (std::string_view line : lines(input)) {
    // skip empty lines
    if (line.size() == 0) { mundane_recursive = !mundane_recursive; continue; }
    
    // if we have a new room, reset the room we are building
    if (line.find("Room") != std::string::npos) {
      // push the current room
      if (current_room_name != '\0') { rooms.emplace(current_room_name, current_room); }
      // start the new room
      current_room.clear();
      current_room_name = line[6];
      current_room.name = current_room_name;
      continue;
    }

    // mundane
    if (mundane_recursive) {
      if (current_room.m_length == 0) current_room.m_length = line.size();
      else if (current_room.m_length != line.size()) throw std::runtime_error("Not a grid");
      ++current_room.m_height;
      current_room.mundane += line;
    }
    // recursive
    else {
      if (current_room.r_length == 0) current_room.r_length = line.size();
      else if (current_room.r_length != line.size()) throw std::runtime_error("Not a grid");
      ++current_room.r_height;
      current_room.recursive += line;
    }
  }
  rooms.emplace(current_room_name, current_room);

  /*
  for (const auto& rkv : rooms) {
    std::cout << rkv.first << " ";
    const Room& rm {rkv.second};
    std::cout << rm.name << " " << rm.m_height << " " << rm.m_length << " " << rm.r_height << " " << rm.r_length << "\n";
    std::cout << rm.mundane << "\n";
    std::cout << rm.recursive << "\n";
  }
  */

  auto t3 {Clock::now()};

 

  auto t4 {Clock::now()};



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
