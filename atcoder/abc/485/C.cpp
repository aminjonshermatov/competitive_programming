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
  int n;
  Scan(n);
  std::vector as(n, 0);
  for (int i = 0; i < n; ++i) {
    Scan(as[i]);
  }

  for (int i = 0, prv = -1; i < n; ++i) {
    auto j = i;
    while (j + 1 < n && as[j + 1] == as[j]) {
      ++j;
    }
    for (int k = i; k <= j; ++k) {
      auto x = n + 1;
      if (prv != -1) {
        x = std::min(x, k - prv);
      }
      if (j + 1 < n) {
        x = std::min(x, j + 1 - k);
      }
      assert(x < n);
      Print(x);
    }
    prv = j;
    i = j;
  }
  Println();
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
