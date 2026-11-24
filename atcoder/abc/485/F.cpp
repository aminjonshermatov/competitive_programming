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
  std::vector cs(n, 0), vs(n, 0);
  for (int i = 0; i < n; ++i) {
    Scan(cs[i], vs[i]);
  }
  std::vector ord(n, 0);
  std::ranges::iota(ord, 0);
  std::ranges::sort(ord, [&](int i, int j) {
    return cs[i] < cs[j];
  });
  auto curV = 0LL;
  std::vector dp(m + 1, 0LL);
  for (int j = 0, ptr = 0; j <= m; ++j) {
    while (ptr < n && cs[ord[ptr]] <= j) {
      curV += vs[ord[ptr++]];
    }
    auto loc = curV;
    if (ptr < n) {
      std::ranges::fill(dp, 0LL);
      for (int i = ptr; i < n; ++i) {
        const auto v = cs[ord[i]] - j;
        for (int w = m; w >= v; --w) {
          dp[w] = std::max(dp[w], dp[w - v] + vs[ord[i]]);
        }
      }
      loc += dp[m];
    }
    Println(loc);
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
