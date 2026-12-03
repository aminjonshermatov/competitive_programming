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
  std::vector<std::string> g;
  for (std::string line; std::getline(std::cin, line);) {
    g.emplace_back(line);
  }
  const int n = std::ssize(g);
  const int m = std::ssize(g[0]);

  auto tot = 0;
  for (int si = 0; si < n; ++si) {
    for (int sj = 0; sj < n; ++sj) {
      if (g[si][sj] != '#') {
        continue;
      }
      for (int fi = si + 1; fi < n; ++fi) {
        for (int fj = sj + 1; fj < n; ++fj) {
          tot += fi - si == fj - sj && g[fi][fj] == '#' && g[si][fj] == '#' && g[fi][sj] == '#';
        }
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
