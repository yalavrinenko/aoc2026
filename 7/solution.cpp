//
// Created by yalavrinenko on 02.12.2020.
//
#include "../main.hpp"
#include <algorithm>
#include <charconv>
#include <complex>
#include <fmt/color.h>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <print>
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

struct Point {
  long x;
  long y;
};

using Eval = std::function<Point(const std::string &obj)>;
using Column = std::function<long(const std::string &obj)>;

struct Instruction {
  std::string object;

  virtual Point evaluate(Eval eval) = 0;
  virtual std::vector<long> matrix_row(Column column, uint64_t size) = 0;
  virtual std::complex<long> vector_row() = 0;
  virtual ~Instruction() = default;
};

struct Is : public Instruction {
  Point point;

  Is(std::string obj, Point p) : point{p} { object = std::move(obj); }

  Point evaluate(Eval eval) override { return point; }
  std::vector<long> matrix_row(Column column, uint64_t size) override {
    std::vector<long> v(size, 0);
    v[column(object)] = 1;
    return v;
  }
  std::complex<long> vector_row() override { return {point.x, point.y}; }
};

struct From : public Instruction {
  std::string other_object;
  Point offset;

  From(std::string obj, std::string other, Point p)
      : other_object{std::move(other)}, offset{p} {
    object = std::move(obj);
  }

  Point evaluate(Eval eval) override {
    const Point &other_point = eval(other_object);
    return {other_point.x + offset.x, other_point.y + offset.y};
  }
  std::vector<long> matrix_row(Column column, uint64_t size) override {
    std::vector<long> v(size, 0);
    v[column(object)] = 1;
    v[column(other_object)] = -1;
    return v;
  }
  std::complex<long> vector_row() override { return {offset.x, offset.y}; }
};

struct Between : public Instruction {
  std::string other_object1;
  std::string other_object2;

  Between(std::string obj, std::string other1, std::string other2)
      : other_object1{std::move(other1)}, other_object2{std::move(other2)} {
    object = std::move(obj);
  }

  Point evaluate(Eval eval) override {
    const Point &p1 = eval(other_object1);
    const Point &p2 = eval(other_object2);
    return {(p1.x + p2.x) / 2, (p1.y + p2.y) / 2};
  }

  std::vector<long> matrix_row(Column column, uint64_t size) override {
    std::vector<long> v(size, 0);
    v[column(object)] = 2;
    v[column(other_object1)] = -1;
    v[column(other_object2)] = -1;
    return v;
  }

  std::complex<long> vector_row() override { return {0, 0}; }
};

struct AOC_Input {
  std::vector<std::unique_ptr<Instruction>> inst;
  std::set<std::string> objects;
};

struct AOC_Reader {
  static std::vector<AOC_Input>
  from_string_vector(const std::vector<std::string> &lines) {
    static const std::regex is_pattern{
        R"(^(\S+) is at ([+-]?\d+),([+-]?\d+)$)"};
    static const std::regex from_pattern{
        R"(^(\S+) is ([+-]?\d+),([+-]?\d+) from (\S+)$)"};
    static const std::regex between_pattern{
        R"(^(\S+) is between (\S+) and (\S+)$)"};

    AOC_Input input;
    for (const auto &line : lines) {
      std::smatch match;
      if (std::regex_match(line, match, is_pattern)) {
        input.objects.insert(match[1].str());
        input.inst.emplace_back(std::make_unique<Is>(
            match[1].str(),
            Point{std::stol(match[2].str()), std::stol(match[3].str())}));
      } else if (std::regex_match(line, match, from_pattern)) {
        input.objects.insert(match[1].str());
        input.objects.insert(match[4].str());
        input.inst.emplace_back(std::make_unique<From>(
            match[1].str(), match[4].str(),
            Point{std::stol(match[2].str()), std::stol(match[3].str())}));
      } else if (std::regex_match(line, match, between_pattern)) {
        input.objects.insert(match[1].str());
        input.objects.insert(match[2].str());
        input.objects.insert(match[3].str());
        input.inst.emplace_back(std::make_unique<Between>(
            match[1].str(), match[2].str(), match[3].str()));
      } else {
        throw std::runtime_error{fmt::format("Invalid instruction: {}", line)};
      }
    }

    std::vector<AOC_Input> result;
    result.emplace_back(std::move(input));
    return result;
  }
};

class AOCDaySolution
    : public AOCSolution<AOCDaySolution, AOC_Input, AOC_Reader> {
  friend AOCSolution;

  std::unordered_map<std::string, std::optional<Point>> map;

  std::vector<std::complex<long double>>
  solve_slae(const std::vector<std::vector<long>> &matrix,
             const std::vector<std::complex<long>> &vector) const {
    const auto row_count = matrix.size();
    if (vector.size() != row_count) {
      throw std::invalid_argument("SLAE matrix and vector sizes do not match");
    }
    const auto column_count = row_count == 0 ? 0 : matrix.front().size();

    std::vector<std::vector<std::complex<long double>>> augmented(
        row_count, std::vector<std::complex<long double>>(column_count + 1));
    long double matrix_scale = 0;
    long double vector_scale = 0;
    for (std::size_t row = 0; row < row_count; ++row) {
      if (matrix[row].size() != column_count) {
        throw std::invalid_argument("SLAE matrix rows must have equal sizes");
      }
      for (std::size_t col = 0; col < column_count; ++col) {
        augmented[row][col] = matrix[row][col];
        matrix_scale = std::max(matrix_scale, std::abs(augmented[row][col]));
      }
      augmented[row][column_count] = {
          static_cast<long double>(vector[row].real()),
          static_cast<long double>(vector[row].imag())};
      vector_scale =
          std::max(vector_scale, std::abs(augmented[row][column_count]));
    }

    const auto tolerance = std::numeric_limits<long double>::epsilon() *
                           std::max(1.0L, matrix_scale) *
                           std::max(row_count, column_count);
    const auto vector_tolerance = std::numeric_limits<long double>::epsilon() *
                                  std::max({1.0L, matrix_scale, vector_scale}) *
                                  std::max(row_count, column_count);
    std::vector<std::size_t> pivot_columns;
    std::size_t pivot_row = 0;
    for (std::size_t col = 0; col < column_count && pivot_row < row_count;
         ++col) {
      auto pivot = pivot_row;
      for (std::size_t row = pivot_row + 1; row < row_count; ++row) {
        if (std::abs(augmented[row][col]) > std::abs(augmented[pivot][col])) {
          pivot = row;
        }
      }
      if (std::abs(augmented[pivot][col]) <= tolerance) {
        continue;
      }

      std::swap(augmented[pivot_row], augmented[pivot]);
      const auto pivot_value = augmented[pivot_row][col];
      for (std::size_t j = col; j <= column_count; ++j) {
        augmented[pivot_row][j] /= pivot_value;
      }

      for (std::size_t row = 0; row < row_count; ++row) {
        if (row == pivot_row) {
          continue;
        }
        const auto factor = augmented[row][col];
        for (std::size_t j = col; j <= column_count; ++j) {
          augmented[row][j] -= factor * augmented[pivot_row][j];
        }
      }
      pivot_columns.push_back(col);
      ++pivot_row;
    }

    for (std::size_t row = pivot_row; row < row_count; ++row) {
      long double row_scale = 0;
      for (std::size_t col = 0; col < column_count; ++col) {
        row_scale = std::max(row_scale, std::abs(augmented[row][col]));
      }
      if (row_scale <= tolerance &&
          std::abs(augmented[row][column_count]) > vector_tolerance) {
        throw std::runtime_error("SLAE has no solution");
      }
    }

    std::vector<std::complex<long double>> result(column_count, 0);
    for (std::size_t row = 0; row < pivot_columns.size(); ++row) {
      result[pivot_columns[row]] = augmented[row][column_count];
    }
    return result;
  }

  Point eval(const std::string &obj,
             const std::vector<std::unique_ptr<Instruction>> &inst) {
    if (!map[obj].has_value()) {
      auto it = std::find_if(inst.begin(), inst.end(), [&obj](const auto &i) {
        return i->object == obj;
      });
      map[obj] = (*it)->evaluate(
          [this, &inst](const std::string &o) { return eval(o, inst); });
    }

    return map[obj].value();
  }

  AOC_Output part1(std::vector<AOC_Input> const &v) {
    auto &ilist = v.front().inst;

    auto shovelPoint = eval("SHOVEL", ilist);
    std::print("{},{}\n", shovelPoint.x, shovelPoint.y);

    return AOC_Output{};
  }

  AOC_Output part2(std::vector<AOC_Input> const &v) {
    std::vector<std::vector<long>> matrix;
    std::vector<std::complex<long>> vector;

    auto &ilist = v.front().inst;
    auto &obj = v.front().objects;

    auto column = [&obj](const std::string &o) {
      return std::distance(obj.begin(), obj.find(o));
    };

    for (auto &inst : ilist) {
      matrix.emplace_back(inst->matrix_row(column, obj.size()));
      vector.emplace_back(inst->vector_row());
    }

    const auto solution = solve_slae(matrix, vector);
    fmt::print("{},{}\n", solution[column("X")].real(),
               solution[column("X")].imag());
    return AOC_Output{};
  }
};

AOC_DAY_SOLUTION(AOCDaySolution);
