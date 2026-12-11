#include "Day11.hpp"

#include <stdexcept>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <string_view>
#include <chrono>
#include <ranges>
#include <vector>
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
  std::int64_t part1{0};
  std::size_t part2{0};

	auto t2 {Clock::now()};

  enum class Op { add, sub };
  enum class Cond { None, gt, lt };
  
  struct Acc {
    Op op;
    std::int64_t op_num;
    Cond cond {Cond::None};
    std::int64_t cond_num {0};
  };

  std::vector<Acc> operations {};
  for (std::string_view line : lines(input)) {
    auto split_view = line | std::views::split(' ') | std::views::transform([&](auto&& r) { return std::string_view(r.begin(), r.end()); });
    std::vector<std::string> tokens(split_view.begin(), split_view.end());

    Op current_op;
    std::int64_t current_op_num;
    Cond current_cond {Cond::None};
    std::int64_t current_cond_num {0};

    if (tokens[3] == "+") {
      current_op = Op::add;
      current_op_num = std::stoll(tokens[4]);
    }
    else {
      current_op = Op::sub;
      current_op_num = std::stoll(tokens[2]);
    }

    if (tokens.size() > 5) {
      if (tokens[7] == ">") {
        current_cond = Cond::gt;
      }
      else {
        current_cond = Cond::lt;
      }
      current_cond_num = std::stoll(tokens[8]);
    }
    operations.push_back(Acc{current_op, current_op_num, current_cond, current_cond_num});
  }

  auto t3 {Clock::now()};

  auto applyAcc = [&](std::int64_t& val, const Acc& acc) {
    switch (acc.cond) {
      case Cond::None: break;
      case Cond::gt: if (val <= acc.cond_num) return; else break;
      case Cond::lt: if (val >= acc.cond_num) return; else break;
    }

    switch (acc.op) {
      case Op::add: { val += acc.op_num; break; }
      case Op::sub: { val = acc.op_num - val; }
    }
  };
 
  part1 = 2026;
  for (const auto& acc : operations) {
    applyAcc(part1, acc);
  }

  auto t4 {Clock::now()};

  /*
  // very slow... all we really need to do is keep track of the number of buckets based off of the conditionals...
  auto invertAcc = [&](std::unordered_set<std::int64_t>& inputs, const Acc& acc) {
    std::unordered_set<std::int64_t> prior_inputs {};
    for (const auto& ii : inputs) {
      std::int64_t inverse_op {};
      switch (acc.op) {
        case Op::add: { inverse_op = ii - acc.op_num; break; }
        case Op::sub: { inverse_op = acc.op_num - ii; }
      }

      switch (acc.cond) {
        case Cond::None: {
          prior_inputs.insert(inverse_op);
          break;
        }
        case Cond::gt: {
          if (ii <= acc.cond_num) prior_inputs.insert(ii);
          if (inverse_op > acc.cond_num) prior_inputs.insert(inverse_op);
          break;
        }
        case Cond::lt: {
          if (ii >= acc.cond_num) prior_inputs.insert(ii);
          if (inverse_op < acc.cond_num) prior_inputs.insert(inverse_op);
        }
      }
    }
    return prior_inputs;
  };

  std::unordered_set<std::int64_t> inputs {2026};
  std::cout << "number of operations: " << operations.size() << "\n";
  std::size_t oo {1};
  for (const auto& acc : operations | std::views::reverse) {
    inputs = invertAcc(inputs, acc);
    std::cout << oo++ << " complete: " << inputs.size() << "\n";
  }

  part2 = inputs.size();
  */

  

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
