//
// Created by yalavrinenko on 02.12.2020.
//
#include "../main.hpp"
#include <charconv>
#include <cstdint>
#include <fmt/color.h>
#include <fmt/core.h>
#include <ranges>
#include <regex>
#include <stdexcept>
#include <string>
#include <string_view>
#include <sys/types.h>
#include <system_error>
#include <unordered_map>
#include <vector>

struct AOC_Output {
  unsigned long value{};
  AOC_Output() = default;
  explicit AOC_Output(auto v) : value{v} {}
  auto operator()() const { return value; }
};

enum class State {
  Unwired,
  Wired,
  Unknown,
};

struct Cell {
  State left, up, right, down;

  bool has_unknown() const {
    return left == State::Unknown || up == State::Unknown ||
           right == State::Unknown || down == State::Unknown;
  }

  uint64_t unwired_count() const {
    uint64_t count = 0;
    for (auto s : {left, up, right, down}) {
      if (s == State::Unwired) {
        count++;
      }
    }
    return count;
  }

  uint64_t wired_count() const {
    uint64_t count = 0;
    for (auto s : {left, up, right, down}) {
      if (s == State::Wired) {
        count++;
      }
    }
    return count;
  }

  uint64_t unknown_count() const {
    uint64_t count = 0;
    for (auto s : {left, up, right, down}) {
      if (s == State::Unknown) {
        count++;
      }
    }
    return count;
  }

  std::vector<Cell> get_candidates() {
    // If Unknown point more than 2, we should make a combination of all
    // possible states where we have 2 wired and 2 unwired
    std::vector<Cell> candidates;
    if (unknown_count() > 2) {
      const uint32_t unknown_count = this->unknown_count();
      for (uint32_t mask = 0; mask < (1u << unknown_count); ++mask) {
        Cell candidate = *this;
        uint32_t unknown_index = 0;
        State *edges[] = {&candidate.left, &candidate.up, &candidate.right,
                          &candidate.down};

        for (auto *edge : edges) {
          if (*edge == State::Unknown) {
            *edge = (mask & (1u << unknown_index)) != 0 ? State::Wired
                                                        : State::Unwired;
            ++unknown_index;
          }
        }

        if (!candidate.has_unknown() && candidate.wired_count() == 2 &&
            candidate.unwired_count() == 2) {
          candidates.push_back(candidate);
        }
      }
    }
    return candidates;
  }
};

static std::unordered_map<char, Cell> cell_by_char{
    {'#', {State::Unwired, State::Unwired, State::Unwired, State::Unwired}},
    {'.', {State::Unknown, State::Unknown, State::Unknown, State::Unknown}},
    {'|', {State::Unwired, State::Wired, State::Unwired, State::Wired}},
    {'-', {State::Wired, State::Unwired, State::Wired, State::Unwired}},
    {'F', {State::Unwired, State::Unwired, State::Wired, State::Wired}},
    {'7', {State::Wired, State::Unwired, State::Unwired, State::Wired}},
    {'L', {State::Unwired, State::Wired, State::Wired, State::Unwired}},
    {'J', {State::Wired, State::Wired, State::Unwired, State::Unwired}},
};

char char_by_cell(Cell const &c) {
  for (auto const &[k, v] : cell_by_char) {
    if (v.left == c.left && v.up == c.up && v.right == c.right &&
        v.down == c.down) {
      return k;
    }
  }
  throw std::runtime_error("No char for cell");
}

static std::unordered_map<char, uint64_t> score_by_char{
    {'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13},
};

struct AOC_Input {
  std::vector<std::string> map;
};

using WireMap = std::vector<std::vector<Cell>>;

struct AOC_Reader {
  static std::vector<AOC_Input>
  from_string_vector(const std::vector<std::string> &lines) {
    AOC_Input in{.map = lines};
    return {in};
  }
};

class AOCDaySolution
    : public AOCSolution<AOCDaySolution, AOC_Input, AOC_Reader> {
  friend AOCSolution;

  auto get_cell(auto i, auto j, WireMap const &map) {
    if (i < 0 || j < 0 || i >= map.size() || j >= map[i].size()) {
      return cell_by_char.at('#');
    }
    return map[i][j];
  };

  auto find_cell(auto i, auto j, WireMap const &map,
                 bool discard_unknown = true) {
    auto left = get_cell(i, j - 1, map);
    auto up = get_cell(i - 1, j, map);
    auto down = get_cell(i + 1, j, map);
    auto right = get_cell(i, j + 1, map);

    Cell c{
        .left = left.right,
        .up = up.down,
        .right = right.left,
        .down = down.up,
    };

    auto unwired_count = c.unwired_count();
    auto wired_count = c.wired_count();

    if (unwired_count == 2) {
      c.left = (c.left == State::Unknown) ? State::Wired : c.left;
      c.up = (c.up == State::Unknown) ? State::Wired : c.up;
      c.right = (c.right == State::Unknown) ? State::Wired : c.right;
      c.down = (c.down == State::Unknown) ? State::Wired : c.down;
      return c;
    }

    if (wired_count == 2) {
      c.left = (c.left == State::Unknown) ? State::Unwired : c.left;
      c.up = (c.up == State::Unknown) ? State::Unwired : c.up;
      c.right = (c.right == State::Unknown) ? State::Unwired : c.right;
      c.down = (c.down == State::Unknown) ? State::Unwired : c.down;
      return c;
    }

    if (discard_unknown)
      return cell_by_char.at('.');
    else
      return c;
  };

  bool wiring_pass(WireMap &map, std::vector<std::string> &char_map) {
    bool changed = false;

    for (auto i : vw::iota(0u, char_map.size())) {
      for (auto j : vw::iota(0u, char_map[i].size())) {
        if (char_map[i][j] == '.') {
          map[i][j] = find_cell(i, j, map);

          auto c = char_by_cell(map[i][j]);
          if (c != char_map[i][j]) {
            char_map[i][j] = c;
            changed = true;
          }
        }
      }
    }

    return changed;
  }

  bool search_single_wire_chain(WireMap &map,
                                std::vector<std::string> &char_map, uint x,
                                uint y, uint length, uint origin_x,
                                uint origin_y) {

    return true;
  }

  void print_char_map(std::vector<std::string> const &char_map) {
    for (auto const &line : char_map) {
      fmt::print("{}\n", line);
    }
  }

  AOC_Output part1(std::vector<AOC_Input> const &v) {
    auto char_map = v.front().map;
    WireMap map(char_map.size(), std::vector<Cell>(char_map.front().size()));

    for (auto i : vw::iota(0u, char_map.size())) {
      for (auto j : vw::iota(0u, char_map[i].size())) {
        map[i][j] = cell_by_char.at(char_map[i][j]);
      }
    }

    while (wiring_pass(map, char_map)) {
    }

    uint64_t score = 0;

    for (auto i : vw::iota(0u, char_map.size())) {
      for (auto j : vw::iota(0u, char_map[i].size())) {
        if (char_map[i][j] != '.' && char_map[i][j] != '#') {
          score += score_by_char.at(char_map[i][j]) * (1 + i + j * 1000);
        }
      }
    }

    return AOC_Output{score};
  }

  AOC_Output part2(std::vector<AOC_Input> const &v) {
    auto char_map = v.front().map;
    WireMap map(char_map.size(), std::vector<Cell>(char_map.front().size()));

    for (auto i : vw::iota(0u, char_map.size())) {
      for (auto j : vw::iota(0u, char_map[i].size())) {
        map[i][j] = cell_by_char.at(char_map[i][j]);
      }
    }

    search_single_wire_chain(map, char_map);

    print_char_map(char_map);

    uint64_t score = 0;

    for (auto i : vw::iota(0u, char_map.size())) {
      for (auto j : vw::iota(0u, char_map[i].size())) {
        if (char_map[i][j] != '.' && char_map[i][j] != '#') {
          score += score_by_char.at(char_map[i][j]) * (1 + i + j * 1000);
        }
      }
    }
    return AOC_Output{score};
  }
};

AOC_DAY_SOLUTION(AOCDaySolution);
