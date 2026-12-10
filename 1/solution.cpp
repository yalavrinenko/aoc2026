//
// Created by yalavrinenko on 02.12.2020.
//
#include "../main.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <unordered_map>
#include <utility>
#include <vector>

struct AOC_Output {
  uint64_t value{};
  AOC_Output() = default;
  explicit AOC_Output(auto v) : value{v} {}
  auto operator()() const { return value; }
};

struct AOC_Input {
  uint64_t value;
};

struct AOC_Reader {
  static std::vector<AOC_Input>
  from_string_vector(const std::vector<std::string> &lines) {
    return lines | vw::transform([](auto &s) {
             return AOC_Input{.value = std::stoull(s)};
           }) |
           as_vector;
  }
};

class AOCDaySolution
    : public AOCSolution<AOCDaySolution, AOC_Input, AOC_Reader> {
  friend AOCSolution;

  AOC_Output part1(std::vector<AOC_Input> const &v) {
    std::unordered_map<uint64_t, uint64_t> counter{};
    for (auto &e : v)
      ++counter[e.value];

    std::vector<std::pair<uint64_t, uint64_t>> flat =
        counter |
        vw::transform([](auto &e) { return std::pair{e.second, e.first}; }) |
        as_vector;

    std::ranges::sort(flat);
    std::ranges::reverse(flat);

    return AOC_Output{flat[0].second * flat[1].second * flat[2].second};
  }

  AOC_Output part2(std::vector<AOC_Input> const &v) {
    std::unordered_map<uint64_t, uint64_t> counter{};
    for (auto &e : v)
      ++counter[e.value];

    std::vector<std::pair<uint64_t, uint64_t>> flat =
        counter |
        vw::transform([](auto &e) { return std::pair{e.second, e.first}; }) |
        as_vector;

    std::ranges::sort(flat);

    return AOC_Output{flat[0].second * flat[1].second * flat[2].second};
  }
};

AOC_DAY_SOLUTION(AOCDaySolution);
