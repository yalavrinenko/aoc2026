//
// Created by yalavrinenko on 02.12.2020.
//
#include "../main.hpp"
#include <charconv>
#include <cstdint>
#include <cstdlib>
#include <fmt/color.h>
#include <fmt/core.h>
#include <fmt/format.h>
#include <fmt/ranges.h>
#include <format>
#include <print>
#include <queue>
#include <ranges>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_map>
#include <vector>

struct AOC_Output {
  unsigned long value{};
  AOC_Output() = default;
  explicit AOC_Output(auto v) : value{v} {}
  auto operator()() const { return value; }
};

struct AOC_Input {
  std::unordered_map<uint32_t, std::set<uint32_t>> grid;
};

struct AOC_Reader {
  static std::vector<AOC_Input>
  from_string_vector(const std::vector<std::string> &lines) {
    AOC_Input in;

    for (auto &line : lines) {
      auto vertex = std::stoul(line.substr(0, line.find('-')));
      auto neigh = line.substr(line.find('-') + 1) | vw::split(',') |
                   vw::transform([](const auto &v) {
                     return std::stoul(std::string(v.begin(), v.end()));
                   });

      for (auto n : neigh) {
        in.grid[vertex].emplace(n);
        in.grid[n].emplace(vertex);
      }
    }
    return {in};
  }
};

class AOCDaySolution
    : public AOCSolution<AOCDaySolution, AOC_Input, AOC_Reader> {
  friend AOCSolution;

  std::unordered_map<uint32_t, uint32_t>
  bfs(const std::unordered_map<uint32_t, std::set<uint32_t>> &grid,
      uint32_t src) const {
    std::unordered_map<uint32_t, uint32_t> distances;
    std::unordered_map<uint32_t, uint32_t> distance_by_vertex{{src, 0}};
    std::queue<uint32_t> frontier;
    frontier.push(src);

    while (!frontier.empty()) {
      const auto vertex = frontier.front();
      frontier.pop();
      const auto distance = distance_by_vertex.at(vertex);
      distances[vertex] = distance;

      const auto neighbors = grid.find(vertex);
      if (neighbors == grid.end()) {
        continue;
      }

      for (const auto neighbor : neighbors->second) {
        if (distance_by_vertex.emplace(neighbor, distance + 1).second) {
          frontier.push(neighbor);
        }
      }
    }

    return distances;
  }

  AOC_Output part1(std::vector<AOC_Input> const &v) {
    auto &grid = v.front().grid;
    auto corner =
        grid |
        vw::filter([](const auto &kv) { return kv.second.size() == 2; }) |
        vw::transform([](const auto &kv) { return kv.first; });

    std::unordered_map<uint32_t, uint32_t> distances;

    for (auto c : corner) {
      auto dmap = bfs(grid, c);
      if (distances.empty()) {
        distances = dmap;
      } else {
        std::unordered_map<uint32_t, uint32_t> next{};
        for (auto [k, v] : distances) {
          if (v == dmap[k]) {
            next[k] = v;
          }
        }
        distances = next;
      }
    }

    return AOC_Output{distances.begin()->first};
  }

  AOC_Output part2(std::vector<AOC_Input> const &v) {
    auto &grid = v.front().grid;

    auto D1 = bfs(grid, 1)[2026];
    auto D2 = bfs(grid, 2)[2026];
    auto D3 = bfs(grid, 3)[2026];

    const auto P1 = std::pair{47, 30};
    const auto P2 = std::pair{29, 59};
    const auto P3 = std::pair{56, 35};

    auto distance = [](const std::pair<uint32_t, uint32_t> &p1,
                       const std::pair<uint32_t, uint32_t> &p2) {
      return std::abs(static_cast<int32_t>(p1.first) -
                      static_cast<int32_t>(p2.first)) +
             std::abs(static_cast<int32_t>(p1.second) -
                      static_cast<int32_t>(p2.second));
    };

    std::vector<std::pair<int, int>> c;

    for (auto x : vw::iota(0u, 100u)) {
      for (auto y : vw::iota(0u, 100u)) {
        if (static_cast<int32_t>(D1) == distance({x, y}, P1) &&
            static_cast<int32_t>(D2) == distance({x, y}, P2) &&
            static_cast<int32_t>(D3) == distance({x, y}, P3)) {
          c.emplace_back(x, y);
        }
      }
    }

    fmt::print("({}, {})\n", c[1].first, c[1].second);
    return AOC_Output{};
  }
};

AOC_DAY_SOLUTION(AOCDaySolution);
