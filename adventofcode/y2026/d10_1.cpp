#include <bits/stdc++.h>

#ifdef LOCAL
#include "debug.hpp"
#else
#define dbg(...) 42
#endif

static constexpr void Scan(auto&& ... args) noexcept { (std::cin >> ... >> args); }
static constexpr void Print(auto&& ... args) noexcept { ((std::cout << args << ' '), ...); }
static constexpr void Println(auto&& ... args) noexcept { Print(std::forward<decltype(args)>(args)...); std::cout << '\n'; }

static std::optional<uint64_t> SolveOne() {
  std::vector<std::string> g;
  for (std::string line; std::getline(std::cin, line) && !line.empty();) {
    g.emplace_back(line);
  }
  if (g.empty()) {
    return std::nullopt;
  }

  const int n = std::ssize(g);
  const int m = std::ssize(g[0]);

  std::queue<std::pair<int, int>> que;
  std::vector dist(n, std::vector(m, n * m + 1));
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      if (g[i][j] == '@') {
        que.emplace(i, j);
        dist[i][j] = 0;
      }
    }
  }
  auto tot = 0;
  while (!que.empty()) {
    const auto [i, j] = que.front();
    que.pop();
    if (g[i][j] == 'S') {
      tot += dist[i][j];
      continue;
    }
    for (int di = -1; di < 2; ++di) {
      for (int dj = -1; dj < 2; ++dj) {
        if (di * di + dj * dj != 1) {
          continue;
        }
        const auto ni = i + di, nj = j + dj;
        if (std::clamp(ni, 0, n - 1) == ni && std::clamp(nj, 0, m - 1) == nj && g[ni][nj] != '#' && dist[i][j] + 1 < dist[ni][nj]) {
          dist[ni][nj] = dist[i][j] + 1;
          que.emplace(ni, nj);
        }
      }
    }
  }
  return tot;
}

static void Solve() {
  auto tot = 1ULL;
  for (auto loc = SolveOne(); loc; loc = SolveOne()) {
    dbg(*loc);
    tot *= *loc;
  }
  Println(tot);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
