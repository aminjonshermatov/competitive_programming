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
  for (std::string line; std::getline(std::cin, line) && !line.empty();) {
    g.emplace_back(line);
  }
  const int n = std::ssize(g);

  auto ok = [&](const int i, const int j) {
    return std::clamp(i, 0, n - 1) == i && std::clamp(j, 0, n - 1) == j && g[i][j] == '#';
  };

  auto tot = 0;
  for (int si = 0; si < n; ++si) {
    for (int sj = 0; sj < n; ++sj) {
      if (!ok(si, sj)) {
        continue;
      }
      for (int di = 0; si + di < n; ++di) {
        for (int dj = 1; sj + dj < n; ++dj) {
          auto f = true;
          f &= ok(si + di, sj + dj);
          f &= ok(si + dj, sj - di);
          f &= ok(si + dj + di, sj - di + dj);
          tot += f;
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
