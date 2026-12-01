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
  std::vector<int> ls(n), ps(n);
  for (int i = 0; i < n; ++i) {
    Scan(ls[i], ps[i]);
  }
  if (ls[n - 1] > n) {
    Println(-1);
    return;
  }
  constexpr auto kInf = std::numeric_limits<long long>::max() / 2;
  std::vector dp(n + 1, kInf);
  dp[1] = 0;
  for (int i = 0; i + 1 < n; ++i) {
    for (int j = n; j > 1; --j) {
      if (ls[i] <= j - 1) {
        dp[j] = std::min(dp[j], dp[j - 1] + ps[i]);
      }
    }
  }
  const auto best = *std::min_element(dp.begin() + ls[n - 1], dp.end());
  Println(best == kInf ? -1 : (best + ps[n - 1]));
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
