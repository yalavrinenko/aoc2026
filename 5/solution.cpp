//
// Created by yalavrinenko on 02.12.2020.
//
#include "../main.hpp"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <fmt/color.h>
#include <fmt/core.h>
#include <memory>
#include <ranges>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_set>
#include <vector>

struct Action {
  virtual uint64_t apply(uint64_t in) = 0;
  virtual ~Action() = default;
};

struct Append : public Action {
  uint64_t value;

  uint64_t apply(uint64_t in) override { return in * 10 + value; }
};

struct Multiply : public Action {
  uint64_t value;

  uint64_t apply(uint64_t in) override { return in * value; }
};

struct Divide : public Action {
  uint64_t value;

  uint64_t apply(uint64_t in) override { return in / value; }
};

struct Replace : public Action {
  uint64_t a;
  uint64_t b;

  uint64_t apply(uint64_t in) override {
    std::string str = std::to_string(in);
    std::replace(str.begin(), str.end(), a + 0x30, b + 0x30);
    return std::stoull(str);
  }
};

struct Octal : public Action {
  uint64_t apply(uint64_t in) override {
    uint64_t result = 0;
    uint64_t place = 1;
    while (in != 0) {
      result += (in % 8) * place;
      in /= 8;
      if (in != 0) {
        place *= 10;
      }
    }
    return result;
  }
};

struct Backspace : public Action {
  uint64_t apply(uint64_t in) override { return in / 10; }
};

struct AOC_Output {
  unsigned long value{};
  AOC_Output() = default;
  explicit AOC_Output(auto v) : value{v} {}
  auto operator()() const { return value; }
};

struct AOC_Input {
  std::unique_ptr<Action> action;
};

struct AOC_Reader {
  static std::vector<AOC_Input>
  from_string_vector(const std::vector<std::string> &lines) {
    std::vector<AOC_Input> actions;

    const auto parse_value = [](std::string_view value) {
      uint64_t parsed{};
      const auto [end, error] =
          std::from_chars(value.data(), value.data() + value.size(), parsed);
      if (value.empty() || error != std::errc{} ||
          end != value.data() + value.size()) {
        throw std::runtime_error{
            fmt::format("Invalid action value: {}", value)};
      }
      return parsed;
    };

    for (const auto &line : lines) {
      std::string_view remaining{line};
      while (true) {
        const auto token_start = remaining.find_first_not_of(" \t\r\n");
        if (token_start == std::string_view::npos) {
          break;
        }
        remaining.remove_prefix(token_start);
        const auto token_end = remaining.find_first_of(" \t\r\n");
        const auto token = remaining.substr(0, token_end);
        remaining = token_end == std::string_view::npos
                        ? std::string_view{}
                        : remaining.substr(token_end);

        if (token.size() < 3 || token.front() != '[' || token.back() != ']') {
          throw std::runtime_error{
              fmt::format("Invalid action syntax: {}", token)};
        }

        const auto body = token.substr(1, token.size() - 2);
        std::unique_ptr<Action> action;
        if (body == "oct") {
          action = std::make_unique<Octal>();
        } else if (body == "bksp") {
          action = std::make_unique<Backspace>();
        } else if (body.front() == '*') {
          auto multiply = std::make_unique<Multiply>();
          multiply->value = parse_value(body.substr(1));
          action = std::move(multiply);
        } else if (body.front() == '/') {
          auto divide = std::make_unique<Divide>();
          divide->value = parse_value(body.substr(1));
          action = std::move(divide);
        } else if (const auto arrow = body.find("->");
                   arrow != std::string_view::npos) {
          if (body.find("->", arrow + 2) != std::string_view::npos) {
            throw std::runtime_error{
                fmt::format("Invalid replace action: {}", token)};
          }
          auto replace = std::make_unique<Replace>();
          replace->a = parse_value(body.substr(0, arrow));
          replace->b = parse_value(body.substr(arrow + 2));
          action = std::move(replace);
        } else {
          auto append = std::make_unique<Append>();
          append->value = parse_value(body);
          action = std::move(append);
        }
        actions.emplace_back(AOC_Input{.action = std::move(action)});
      }
    }

    return actions;
  }
};

class AOCDaySolution
    : public AOCSolution<AOCDaySolution, AOC_Input, AOC_Reader> {
  friend AOCSolution;

  AOC_Output part1(std::vector<AOC_Input> const &v) {
    auto solution = 0ULL;

    std::unordered_set<uint64_t> unique;

    for (auto i : vw::iota(0UL, v.size())) {
      for (auto j : vw::iota(0UL, v.size())) {
        for (auto k : vw::iota(0UL, v.size())) {
          auto value = 0ULL;
          value = v[i].action->apply(value);
          value = v[j].action->apply(value);
          value = v[k].action->apply(value);

          if (!unique.contains(value)) {
            unique.emplace(value);
            solution += value;
          }
        }
      }
    }

    return AOC_Output{solution};
  }

  std::set<uint64_t> global_unique{};

  void make_combinations(std::vector<AOC_Input> const &v, uint64_t curr) {
    std::vector<uint64_t> pending{curr};
    std::unordered_set<uint64_t> expanded{curr};

    while (!pending.empty()) {
      const auto current = pending.back();
      pending.pop_back();

      for (const auto &input : v) {
        const auto next = input.action->apply(current);
        if (next < 10'000) {
          global_unique.emplace(next);
          if (expanded.emplace(next).second) {
            pending.emplace_back(next);
          }
        }
      }
    }
  }

  AOC_Output part2(std::vector<AOC_Input> const &v) {
    make_combinations(v, 0);

    uint64_t result = 0;
    for (auto e : global_unique) {
      result += e;
    }

    return AOC_Output{result};
  }
};

AOC_DAY_SOLUTION(AOCDaySolution);
