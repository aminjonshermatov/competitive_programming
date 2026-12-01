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
  std::map<int, int> qty;
  for (int i = 0; i < n; ++i) {
    int x;
    Scan(x);
    ++qty[x];
  }
  for (int i = 0; i < m; ++i) {
    int a, b;
    Scan(a, b);
    --qty[a];
    ++qty[b];
  }
  for (auto [a, b] : qty) {
    if (b > 0) {
      Print(a);
    }
  }
  Println();
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
