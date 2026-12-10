//
// Created by yalavrinenko on 02.12.2020.
//
#include "../main.hpp"
#include <charconv>
#include <cstdint>
#include <deque>
#include <fmt/color.h>
#include <fmt/core.h>
#include <print>
#include <ranges>
#include <regex>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

struct AOC_Output {
  unsigned long value{};
  AOC_Output() = default;
  explicit AOC_Output(auto v) : value{v} {}
  auto operator()() const { return value; }
};

struct AOC_Input {
  std::string line;
};

struct AOC_Reader {
  static std::vector<AOC_Input>
  from_string_vector(const std::vector<std::string> &lines) {
    return lines | vw::transform([](auto &l) { return AOC_Input{.line = l}; }) |
           as_vector;
  }
};

class AOCDaySolution
    : public AOCSolution<AOCDaySolution, AOC_Input, AOC_Reader> {
  friend AOCSolution;

  std::string trivial_pattern_match(const std::string &line) {
    std::string pattern{line[0]};

    auto pattern_id = 0;
    for (auto i = 1UL; i < line.size(); ++i) {
      if (pattern[pattern_id] == line[i]) {
        pattern_id = (pattern_id + 1) % pattern.size();
      } else {
        pattern_id = 0;
        pattern = line.substr(0, i + 1);
      }
    }

    return pattern;
  }

  bool cmpstr(std::string &pattern, const std::string &ref, uint64_t pos) {
    for (auto i = pos, j = 0UL; i < ref.size() && j < pattern.size();
         ++i, ++j) {
      if (pattern[j] != ref[i] && pattern[j] != '?' && ref[i] != '?')
        return false;

      if (pattern[j] == '?')
        pattern[j] = ref[i];
    }

    return true;
  }

  uint64_t smort_pattern_match(const std::string &line) {
    auto slen = 1UL;
    for (; slen <= line.size(); ++slen) {
      std::string substr = line.substr(0, slen);

      bool isOk = true;
      for (auto sp = substr.length(); sp < line.size() && isOk == true;
           sp += substr.length()) {
        isOk = cmpstr(substr, line, sp);
      }
      if (isOk) {
        return slen;
      }
    }

    return slen;
  }

  AOC_Output part1(std::vector<AOC_Input> const &v) {
    auto count = 0UL;
    for (auto e : v) {
      count += smort_pattern_match(e.line);
    }
    return AOC_Output{count};
  }

  AOC_Output part2(std::vector<AOC_Input> const &v) {
    std::string line = "";
    for (auto &e : v) {
      line += e.line;
    }
    return AOC_Output{smort_pattern_match(line)};
  }
};

AOC_DAY_SOLUTION(AOCDaySolution);
