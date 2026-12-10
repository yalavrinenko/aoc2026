//
// Created by yalavrinenko on 02.12.2020.
//
#include "../main.hpp"
#include <charconv>
#include <cstdint>
#include <fmt/color.h>
#include <fmt/core.h>
#include <print>
#include <ranges>
#include <regex>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_map>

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
    return {AOC_Input{.line = lines.front()}};
  }
};

class AOCDaySolution
    : public AOCSolution<AOCDaySolution, AOC_Input, AOC_Reader> {
  friend AOCSolution;

  static constexpr std::string_view waypoints = "roygbv";
  uint32_t distance(uint32_t pos, char next) const {
    auto step = 1;
    for (auto i = (pos + 1) % waypoints.size(); next != waypoints[i];
         i = (i + 1) % waypoints.size()) {
      ++step;
    }
    return step;
  }

  AOC_Output part1(std::vector<AOC_Input> const &v) {
    const auto &prog = v.front().line;
    uint64_t total = 0;
    uint64_t pos = 0;
    for (auto c : prog) {
      auto ds = distance(pos, c);
      total += ds;
      pos = (pos + ds) % waypoints.size();
    }
    return AOC_Output{total};
  }

  AOC_Output part2(std::vector<AOC_Input> const &v) {
    std::unordered_map<char, uint64_t> distr{};
    const auto &prog = v.front().line;
    for (auto c : prog)
      ++distr[c];

    static constexpr std::string_view jump_map{"rvbgyo"};
    auto pos = 0;
    auto total = 0UL;

    for (auto i : vw::iota(0UL, jump_map.size())) {
      if (distr[jump_map[i]]) {
        const auto ds = distance(pos, jump_map[i]);
        total += ds;
        total += (distr[jump_map[i]] - 1) * 6;

        pos = (pos + ds) % waypoints.size();
      }
    }

    return AOC_Output{total};
  }
};

AOC_DAY_SOLUTION(AOCDaySolution);
