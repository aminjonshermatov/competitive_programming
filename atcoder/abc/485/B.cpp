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
  int n, m;
  Scan(n, m);
  std::vector rs(n, 0), cs(m, 0);
  for (int i = 0; i < n; ++i) {
    std::string l;
    Scan(l);
    for (int j = 0; j < m; ++j) {
      if (l[j] == 'x') {
        ++rs[i], ++cs[j];
      }
    }
  }
  for (int i = 0; i < n; ++i) {
    if (rs[i] == m) {
      Println("Faucet", i + 1);
      return;
    }
  }
  for (int j = 0; j < m; ++j) {
    if (cs[j] == n) {
      Println("Drain", j + 1);
      return;
    }
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
