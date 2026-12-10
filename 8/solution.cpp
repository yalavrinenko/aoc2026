//
// Created by yalavrinenko on 02.12.2020.
//
#include "../main.hpp"
#include <charconv>
#include <cstdint>
#include <deque>
#include <fmt/color.h>
#include <fmt/core.h>
#include <format>
#include <print>
#include <ranges>
#include <regex>
#include <span>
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
  std::string seed;
  uint64_t start;
  uint64_t length;
};

struct AOC_Reader {
  static std::vector<AOC_Input>
  from_string_vector(const std::vector<std::string> &lines) {
    constexpr std::string_view seed_prefix{"Seed: "};
    constexpr std::string_view start_prefix{"Password start: "};
    constexpr std::string_view length_prefix{"Password length: "};

    if (lines.size() < 3) {
      throw std::invalid_argument{"Expected three input lines"};
    }

    auto value_after = [](const std::string &line, std::string_view prefix) {
      if (!line.starts_with(prefix)) {
        throw std::invalid_argument{
            fmt::format("Expected input line to start with '{}'", prefix)};
      }
      return std::string_view{line}.substr(prefix.size());
    };
    auto parse_number = [](std::string_view value) {
      uint64_t result{};
      auto [end, error] =
          std::from_chars(value.data(), value.data() + value.size(), result);
      if (error != std::errc{} || end != value.data() + value.size()) {
        throw std::invalid_argument{
            fmt::format("Invalid numeric input: '{}'", value)};
      }
      return result;
    };

    return {AOC_Input{
        .seed = std::string{value_after(lines[0], seed_prefix)},
        .start = parse_number(value_after(lines[1], start_prefix)),
        .length = parse_number(value_after(lines[2], length_prefix))}};
  }
};

class AOCDaySolution
    : public AOCSolution<AOCDaySolution, AOC_Input, AOC_Reader> {
  friend AOCSolution;

  std::pair<uint64_t, uint64_t> find_last_step(uint64_t length,
                                               uint64_t start) {
    auto step = 0ULL;
    while (start >= length) {
      ++step;
      length += step;
    }
    return {step, length};
  }

  char identify(std::string const &seed, uint64_t pos, uint64_t step,
                uint64_t length) {
    if (pos < seed.length()) {
      return seed[pos];
    }

    auto Pdash = step - (length - pos);
    auto Pprev = (step - 1) + (step - Pdash - 1);

    auto [pstep, plength] = find_last_step(seed.length(), Pprev);

    return identify(seed, Pprev, pstep, plength);
  }

  AOC_Output part1(std::vector<AOC_Input> const &v) {
    auto length = v[0].length;
    auto start = v[0].start - 1;

    for (auto i = 0ULL; i < length; ++i) {
      auto pos = start + i;
      auto [last_step, last_length] = find_last_step(v[0].seed.length(), pos);
      std::print("{}", identify(v[0].seed, pos, last_step, last_length));
    }
    std::print("\n");

    return AOC_Output{};
  }

  AOC_Output part2(std::vector<AOC_Input> const &v) {
    auto length = v[0].length;
    auto start = v[0].start - 1 + 100000000000000ULL;

    for (auto i = 0ULL; i < length; ++i) {
      auto pos = start + i;
      auto [last_step, last_length] = find_last_step(v[0].seed.length(), pos);
      std::print("{}", identify(v[0].seed, pos, last_step, last_length));
    }
    std::print("\n");

    return AOC_Output{};
  }
};

AOC_DAY_SOLUTION(AOCDaySolution);
