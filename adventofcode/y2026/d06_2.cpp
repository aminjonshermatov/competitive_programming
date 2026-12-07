#include <bits/stdc++.h>

#ifdef LOCAL
#include "debug.hpp"
#else
#define dbg(...) 42
#endif

static constexpr void Scan(auto&& ... args) noexcept { (std::cin >> ... >> args); }
static constexpr void Print(auto&& ... args) noexcept { ((std::cout << args << ' '), ...); }
static constexpr void Println(auto&& ... args) noexcept { Print(std::forward<decltype(args)>(args)...); std::cout << '\n'; }

static void Solve() {
  std::map<int, std::set<int>> g;
  for (std::string line; std::getline(std::cin, line) && !line.empty();) {
    const auto dPos = line.find('-');
    assert(dPos != std::string::npos);
    int from;
    auto [p0, e0] = std::from_chars(line.data(), line.data() + dPos, from);
    assert(e0 == std::errc{});
    for (auto pos = dPos + 1; pos < line.size();) {
      const auto nxt = std::min(line.find(',', pos), line.size());
      int to;
      auto [p1, e1] = std::from_chars(line.data() + pos, line.data() + nxt, to);
      assert(e1 == std::errc{});
      pos = nxt + 1;
      g[from].emplace(to);
      g[to].emplace(from);
    }
  }
  auto deg = [&](const int v) -> int { return g.at(v).size(); };

  int corner = -1;
  for (const auto& [u, vs] : g) {
    if (vs.size() == 2) {
      corner = u;
      break;
    }
  }
  assert(corner != -1);
  std::vector row = {corner};
  for (int prev = -1, cur = corner;;) {
    int nxt = -1;
    for (const int u : g.at(cur)) {
      if (u != prev && deg(u) <= 3) {
        nxt = u;
        break;
      }
    }
    assert(nxt != -1);
    row.push_back(nxt);
    prev = cur; cur = nxt;
    if (deg(cur) == 2) {
      break;
    }
  }
  const int w = row.size();
  assert(w * w == g.size());

  std::vector sq(w, std::vector(w, -1));
  sq[0] = row;
  std::set used(row.begin(), row.end());
  for (int i = 1; i < w; ++i) {
    for (int j = 0; j < w; ++j) {
      int found = -1;
      for (int u : g.at(sq[i - 1][j])) {
        if (!used.contains(u)) {
          found = u;
          break;
        }
      }
      assert(found != -1);
      sq[i][j] = found;
      used.insert(found);
    }
  }

  std::map<int, std::pair<int, int>> pos;
  auto prep = [&] {
    pos.clear();
    for (int i = 0; i < w; ++i) {
      for (int j = 0; j < w; ++j) {
        pos[sq[i][j]] = {i, j};
      }
    }
  };
  auto rot = [&] {
    for (int i = 0; i < w; ++i) {
      for (int j = i + 1; j < w; ++j) {
        std::swap(sq[i][j], sq[j][i]);
      }
    }
    for (auto& r : sq) {
      std::ranges::reverse(r);
    }
  };
  auto mirror = [&] {
    for (auto& r : sq) {
      std::ranges::reverse(r);
    }
  };

  constexpr std::array kPos = {
    std::pair{-1, -1},
    std::pair{47, 30},
    std::pair{29, 59},
    std::pair{56, 35}
  };

  auto ok = [&] {
    for (int x = 1; x <= 3; ++x) {
      for (int y = 1; y <= 3; ++y) {
        if (kPos[x].first - kPos[y].first != pos[x].first - pos[y].first) {
          return false;
        }
        if (kPos[x].second - kPos[y].second != pos[x].second - pos[y].second) {
          return false;
        }
      }
    }
    return true;
  };

  bool found = false;
  for (int m = 0; m < 2 && !found; ++m, mirror()) {
    for (int r = 0; r < 4; ++r, rot()) {
      prep();
      if (ok()) {
        found = true;
        break;
      }
    }
  }
  assert(found);

  constexpr int kX = 2026;
  Println(pos[kX].first, pos[kX].second);
  Println(pos[kX].first + kPos[1].first - pos[1].first);
  Println(pos[kX].second + kPos[1].second - pos[1].second);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
