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
  constexpr int kB = 20;
  std::vector jmp(kB, std::vector(n, 0));
  for (int i = 0; i < n; ++i) {
    int p;
    Scan(p);
    jmp[0][i] = p - 1;
  }
  for (int i = 1; i < kB; ++i) {
    for (int j = 0; j < n; ++j) {
      jmp[i][j] = jmp[i - 1][jmp[i - 1][j]];
    }
  }
  std::vector qty(n, 0);
  for (int i = 0; i < n; ++i) {
    ++qty[jmp[kB - 1][i]];
  }
  dbg(qty);
  auto tot = n * 1LL * (n - 1) / 2;
  dbg(tot);
  auto lhs = 0LL;
  for (int i = 0; i < n; ++i) {
    tot -= lhs * qty[i];
    lhs += qty[i];
  }
  Println(tot);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
