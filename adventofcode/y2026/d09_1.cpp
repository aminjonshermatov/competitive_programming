#include <bits/stdc++.h>

#ifdef LOCAL
#include "debug.hpp"
#else
#define dbg(...) 42
#endif

static constexpr void Scan(auto&& ... args) noexcept { (std::cin >> ... >> args); }
static constexpr void Print(auto&& ... args) noexcept { ((std::cout << args << ' '), ...); }
static constexpr void Println(auto&& ... args) noexcept { Print(std::forward<decltype(args)>(args)...); std::cout << '\n'; }

namespace {

enum class Direction : uint8_t {
  None = 0,
  L = 1 << 0,
  R = 1 << 1,
  U = 1 << 2,
  D = 1 << 3,
};
constexpr Direction operator|(const Direction lhs, const Direction rhs) {
  return static_cast<Direction>(static_cast<uint8_t>(lhs) | static_cast<uint8_t>(rhs));
}
constexpr Direction operator&(const Direction lhs, const Direction rhs) {
  return static_cast<Direction>(static_cast<uint8_t>(lhs) & static_cast<uint8_t>(rhs));
}

constexpr std::string_view kChars = "|-F7LJ";
constexpr std::array kShapes{
  Direction::U | Direction::D, Direction::L | Direction::R, Direction::D | Direction::R,
  Direction::D | Direction::L, Direction::U | Direction::R, Direction::U | Direction::L,
};
constexpr std::array kCost{2, 3, 5, 7, 11, 13};
constexpr uint8_t kAllShapes = 0b111111;

constexpr uint8_t Facing(const Direction d) {
  uint8_t r = 0;
  for (int k = 0; k < 6; ++k) {
    if ((kShapes[k] & d) != Direction::None) { r |= 1 << k; }
  }
  return r;
}

constexpr std::array kD{
  std::tuple{Direction::L, 0, -1, Direction::R},
  std::tuple{Direction::R, 0, +1, Direction::L},
  std::tuple{Direction::U, -1, 0, Direction::D},
  std::tuple{Direction::D, +1, 0, Direction::U},
};

}  // namespace

static void Solve() {
  std::vector<std::string> g;
  for (std::string line; std::getline(std::cin, line) && !line.empty();) {
    g.emplace_back(line);
  }
  const int n = std::ssize(g);
  const int m = std::ssize(g[0]);

  std::vector cand(n, std::vector<uint8_t>(m, 0));
  std::vector<std::pair<int, int>> que;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      if (const char c = g[i][j]; c == '.') {
        cand[i][j] = kAllShapes;
        que.emplace_back(i, j);
      } else if (c != '#') {
        const auto k = kChars.find(c);
        assert(k != std::string_view::npos);
        cand[i][j] = 1 << k;
      }
    }
  }
  auto at = [&](const int i, const int j) -> uint8_t {
    return (0 <= i && i < n && 0 <= j && j < m) ? cand[i][j] : 0;
  };

  const std::set dmg(que.begin(), que.end());
  auto inq = dmg;
  for (int qPtr = 0; qPtr < std::ssize(que); ++qPtr) {
    const auto [i, j] = que[qPtr];
    inq.erase(que[qPtr]);

    uint8_t nd = 0;
    for (int k = 0; k < 6; ++k) {
      if ((cand[i][j] >> k & 1) == 0) { continue; }
      bool f = true;
      for (const auto& [cur, di, dj, opp] : kD) {
        const uint8_t nb = at(i + di, j + dj);
        const uint8_t face = Facing(opp);
        if ((kShapes[k] & cur) != Direction::None) {
          f = f && (nb & face) != 0;
        } else {
          f = f && (nb == 0 || (nb & ~face) != 0);
        }
      }
      if (f) { nd |= 1 << k; }
    }

    if (nd != cand[i][j]) {
      cand[i][j] = nd;
      for (const auto& [_, di, dj, __] : kD) {
        if (const std::pair np(i + di, j + dj); dmg.contains(np) && !inq.contains(np)) {
          que.emplace_back(np);
          inq.insert(np);
        }
      }
    }
  }

  long long tot = 0;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      if (std::popcount(cand[i][j]) == 1) {
        tot += kCost[std::countr_zero(cand[i][j])] * (1 + i + 1000LL * j);
      }
    }
  }
  Println(tot);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
