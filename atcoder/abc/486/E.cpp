#include <bits/stdc++.h>

#ifdef LOCAL
#include "debug.hpp"
#else
#define dbg(...) 42
#endif

static constexpr void Scan(auto&& ... args) noexcept { (std::cin >> ... >> args); }
static constexpr void Print(auto&& ... args) noexcept { ((std::cout << args << ' '), ...); }
static constexpr void Println(auto&& ... args) noexcept { Print(std::forward<decltype(args)>(args)...); std::cout << '\n'; }

static constexpr auto IMax(auto& a, const auto b) noexcept {
  return a < b && (a = b, true);
}

static void Solve() {
  int n, m;
  Scan(n, m);
  std::vector<std::array<int, 3>> es(m);
  for (auto& [u, v, w] : es) {
    Scan(u, v, w);
    --u; --v;
  }
  std::ranges::sort(es, [&](auto& a, auto& b) { return a[2] < b[2]; });
  std::vector dp(n, 0LL);
  for (int i = 0; i < m; ++i) {
    auto j = i;
    while (j + 1 < m && es[j][2] == es[j + 1][2]) {
      ++j;
    }
    std::map<int, long long> ndp;
    for (int k = i; k <= j; ++k) {
      IMax(ndp[es[k][0]], dp[es[k][1]] + es[k][2]);
      IMax(ndp[es[k][1]], dp[es[k][0]] + es[k][2]);
    }
    for (const auto [v, w] : ndp) {
      IMax(dp[v], w);
    }
    i = j;
  }
  Println(std::ranges::max(dp));
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  Scan(t);
  while (t-- > 0) {
    Solve();
  }
}
