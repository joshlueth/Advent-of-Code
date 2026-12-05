#include "Day5.hpp"

#include <stdexcept>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <string_view>
#include <chrono>
#include <ranges>
#include <functional>
#include <unordered_set>
#include <cmath>
#include <utility>
#include <set>
#include <stack>
#include <array>
#include <cstdint>
#include <algorithm>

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
  std::size_t part1{0}, part2{0}, part3{0};

	auto t2 {Clock::now()};

  std::string_view line;
  for (std::string_view ll : lines(input)) {
    line = ll;
  }

  auto t3 {Clock::now()};

  auto append = [&](std::size_t num, std::size_t A) { return 10*num + A; };
  auto multiply = [&](std::size_t num, std::size_t A) { return num*A; };
  auto divide = [&](std::size_t num, std::size_t A) { return num/A; };
  auto replace = [&](std::size_t num, std::size_t A, std::size_t B) {
    std::string num_str {std::to_string(num)};
    std::replace(num_str.begin(), num_str.end(), char('0'+A), char('0'+B));
    return std::stoull(num_str);
  };
  auto octal = [&](std::size_t num) { 
    if (num==0) return num;
    std::string oct {};
    while (num>0) {
      oct = std::to_string(num%8) + oct;
      num /= 8;
    }
    return std::stoull(oct);
  };
  auto backspace = [&](std::size_t num) { return num/10; };

  std::vector<std::function<std::size_t(std::size_t)>> buttons;
  auto addButton = [&](std::string bb) {
    if (bb=="bksp") buttons.push_back(backspace);
    else if (bb=="oct") buttons.push_back(octal);
    else if (bb[0]=='/') buttons.push_back([bb,divide](std::size_t n) { return divide(n,std::stoull(bb.substr(1)));});
    else if (bb[0]=='*') buttons.push_back([bb,multiply](std::size_t n) { return multiply(n,std::stoull(bb.substr(1)));});
    else if (bb.size()>1 && bb[1]=='-') buttons.push_back([bb,replace](std::size_t n) { return replace(n,static_cast<std::size_t>(bb[0]-'0'),static_cast<std::size_t>(bb[3]-'0'));});
    else buttons.push_back([bb,append](std::size_t n) { return append(n,std::stoull(bb));});
  };

  std::size_t pos {line.find('[')};
  while (pos != std::string::npos) {
    std::size_t end {line.find(']',pos+1)};
    std::string instruction {line.data()+pos+1,end-pos-1};
    addButton(instruction);
    pos = line.find('[',pos+1);
  }

  /*
  std::cout << append(0,3) << " " << append(3,3) << "\n";
  std::cout << multiply(0,11) << " " << multiply(123,11) << "\n";
  std::cout << divide(118,7) << " " << divide(divide(118,7),7) << "\n";
  std::cout << replace(101,1,8) << " " << replace(0,0,8) << "\n";
  std::cout << octal(123) << " " << octal(octal(123)) << "\n";
  std::cout << backspace(26) << " " << backspace(backspace(26)) << " " << backspace(backspace(backspace(26))) << "\n";
  */

  std::unordered_set<std::size_t> result1 {};
  for (std::size_t i1 {0}; i1<buttons.size(); ++i1) {
    std::size_t num1 {buttons[i1](0)};
    for (std::size_t i2 {0}; i2<buttons.size(); ++i2) {
      std::size_t num2 {buttons[i2](num1)};
      for (std::size_t i3 {0}; i3<buttons.size(); ++i3) {
        std::size_t num3 {buttons[i3](num2)};
        result1.insert(num3);
      }
    }
  }

  for (const auto& rr : result1) {
    part1 += rr;
  }

  auto t4 {Clock::now()};

  std::unordered_set<std::size_t> result2 {};

  auto recurse = [&](auto& self, std::size_t num) -> void {
    // if we have seen the button before, skip
    if (result2.find(num) != result2.end()) return;

    // add number to result: possible to achieve
    result2.insert(num);

    // press all button combinations from this number
    for (std::size_t nb {0}; nb<buttons.size(); ++nb) {
      std::size_t result {buttons[nb](num)};
      if (result>=10000) continue;
      self(self, result);
    }
  };

  recurse(recurse, 0);

  for (const auto& rr : result2) {
    part2 += rr;
  }

  auto t5 {Clock::now()};

  std::unordered_set<std::size_t> result3 {};

  std::stack<std::size_t> stack {};
  stack.push(0);

  while (!stack.empty()) {
    std::size_t num {stack.top()};
    stack.pop();
    if (result3.find(num) != result3.end()) { continue; }
    result3.insert(num);
    for (std::size_t nb {0}; nb<buttons.size(); ++nb) {
      std::size_t res {buttons[nb](num)};
      if (res<10000 && result3.find(res)==result3.end()) {
        stack.push(res);
      }
    }
  }

  for (const auto& rr : result3) {
    part3 += rr;
  }

  auto t6 {Clock::now()};

  auto t7 {Clock::now()};

  // ---------------- Part 4: optimized ----------------
  // Buttons as plain data (no std::function, no strings), decoded once.
  enum class Op : unsigned char { Append, Mul, Div, Replace, Oct, Bksp };
  struct Btn { Op op; std::uint32_t a; std::uint32_t b; };

  std::vector<Btn> btns;
  {
    auto num = [](std::string_view s) {
      std::uint32_t v {0};
      for (char c : s) v = v*10 + static_cast<std::uint32_t>(c-'0');
      return v;
    };
    std::size_t p {line.find('[')};
    while (p != std::string_view::npos) {
      std::size_t e {line.find(']', p+1)};
      std::string_view bb {line.substr(p+1, e-p-1)};
      if      (bb == "bksp")                     btns.push_back({Op::Bksp, 0, 0});
      else if (bb == "oct")                      btns.push_back({Op::Oct, 0, 0});
      else if (bb[0] == '/')                     btns.push_back({Op::Div, num(bb.substr(1)), 0});
      else if (bb[0] == '*')                     btns.push_back({Op::Mul, num(bb.substr(1)), 0});
      else if (bb.size() > 1 && bb[1] == '-')    btns.push_back({Op::Replace,
                                                   static_cast<std::uint32_t>(bb[0]-'0'),
                                                   static_cast<std::uint32_t>(bb[3]-'0')});
      else                                       btns.push_back({Op::Append, num(bb), 0});
      p = line.find('[', e+1);
    }
  }

  constexpr std::uint32_t LIMIT {10000};

  auto press = [](const Btn& b, std::uint32_t n) -> std::uint32_t {
    switch (b.op) {
      case Op::Append: return 10*n + b.a;
      case Op::Mul:    return n * b.a;
      case Op::Div:    return n / b.a;
      case Op::Bksp:   return n / 10;
      case Op::Oct: {                       // base-8 digits read as decimal
        std::uint32_t out {0}, mul {1};
        while (n) { out += (n & 7u) * mul; n >>= 3; mul *= 10; }
        return out;
      }
      case Op::Replace: {                   // swap digit a -> b, numerically
        if (n == 0) return b.a == 0 ? b.b : 0;
        std::uint32_t out {0}, mul {1};
        while (n) {
          std::uint32_t d {n % 10}; n /= 10;
          out += (d == b.a ? b.b : d) * mul;
          mul *= 10;
        }
        return out;
      }
    }
    return LIMIT;
  };

  // Flat visited array + fixed-size stack: each state is pushed at most once.
  std::array<bool, LIMIT> seen {};
  std::array<std::uint16_t, LIMIT> todo;
  std::size_t top {0};

  seen[0] = true;
  todo[top++] = 0;
  std::size_t part4 {0};

  while (top) {
    std::uint32_t n {todo[--top]};
    part4 += n;
    for (const Btn& b : btns) {
      std::uint32_t r {press(b, n)};
      if (r < LIMIT && !seen[r]) {
        seen[r] = true;
        todo[top++] = static_cast<std::uint16_t>(r);
      }
    }
  }

  auto t8 {Clock::now()};

	std::cout << "Program took, in microseconds:" << "\n";
	std::cout << "  Total Time:               " << us(t6-t1) << "\n";
	std::cout << "  Reading in Input File:    " << us(t2-t1) << "\n";
  std::cout << "  Total Time In Problem:    " << us(t6-t2) << "\n";
  std::cout << "  Parsing:                  " << us(t3-t2) << "\n";
	std::cout << "  Problem Solving (Part 1): " << us(t4-t3) << "\n";
	std::cout << "  Problem Solving (Part 2): " << us(t5-t4) << "\n";
	std::cout << "  Problem Solving (Part 3): " << us(t6-t5) << "\n";
  std::cout << "  Problem Solving (Part 4): " << us(t8-t7) << "\n";

  std::cout << "\n";
  std::cout << "Part 1: " << part1 << "\n";
  std::cout << "Part 2: " << part2 << "\n";
  std::cout << "Part 3: " << part3 << "\n";
  std::cout << "Part 4: " << part4 << "\n";

	return 0;
}
