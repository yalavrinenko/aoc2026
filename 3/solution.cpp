//
// Created by yalavrinenko on 02.12.2020.
//
#include "../main.hpp"
#include <charconv>
#include <cstdint>
#include <fmt/color.h>
#include <fmt/core.h>
#include <optional>
#include <print>
#include <ranges>
#include <regex>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

struct AOC_Output {
  unsigned long value{};
  AOC_Output() = default;
  explicit AOC_Output(auto v) : value{v} {}
  auto operator()() const { return value; }
};

struct AOC_Input {
  std::vector<std::string> map;
};

struct AOC_Reader {
  static std::vector<AOC_Input>
  from_string_vector(const std::vector<std::string> &lines) {
    return {AOC_Input{.map = lines}};
  }
};

class AOCDaySolution
    : public AOCSolution<AOCDaySolution, AOC_Input, AOC_Reader> {
  friend AOCSolution;

  auto next_distance(uint64_t pos, const std::string &line) {
    std::vector<uint64_t> vlist{};
    for (const auto i : vw::iota(pos + 1, line.size())) {
      if (line[i] == '#')
        vlist.emplace_back(i);
    }
    return vlist;
  }

  auto next_distance(const std::vector<std::string> &map, std::size_t i,
                     std::size_t j) {
    std::vector<std::pair<std::size_t, std::size_t>> points{};
    for (auto row = i; row < map.size(); ++row) {
      for (auto col = j + 1; col < map[row].size(); ++col) {
        if (map[row][col] == '#')
          if (!(row == i && col == j)) {
            points.emplace_back(row, col);
          }
      }
    }
    return points;
  }

  AOC_Output part1(std::vector<AOC_Input> const &v) {
    auto count = 0UL;
    auto &map = v.front().map;
    auto access = [&map](auto i, auto j) {
      return (i < map.size()) && (j < map.front().size()) ? map[i][j] : '.';
    };
    for (auto i = 0u; i < map.size(); ++i) {
      for (auto j = 0u; j < map.front().size(); ++j) {
        if (map[i][j] == '#') {
          auto vlist = next_distance(j, map[i]);
          for (auto v : vlist) {
            const auto edge = v - j;
            if (edge > 0) {
              count += (access(i, j) == '#' && access(i, j + edge) == '#' &&
                        access(i + edge, j) == '#' &&
                        access(i + edge, j + edge) == '#');
            }
          }
        }
      }
    }
    return AOC_Output{count};
  }

  AOC_Output part2(std::vector<AOC_Input> const &v) {
    auto count = 0UL;
    const auto &map = v.front().map;
    auto access = [&map](std::size_t i, std::size_t j) {
      auto s = i >= 0 && i < map.size() && j >= 0 && j < map[i].size()
                   ? map[i][j]
                   : '.';
      return s;
    };

    for (std::size_t i = 0; i < map.size(); ++i) {
      for (std::size_t j = 0; j < map[i].size(); ++j) {
        if (map[i][j] != '#')
          continue;

        const auto candidates = next_distance(map, i, j);
        for (const auto &[ri, rj] : candidates) {
          const auto drow = ri - i;
          const auto dcol = rj - j;

          count += access(ri + dcol, rj - drow) == '#' &&
                   access(i + dcol, j - drow) == '#';
        }
      }
    }

    return AOC_Output{count};
  }
};

AOC_DAY_SOLUTION(AOCDaySolution);
