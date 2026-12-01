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
  std::map<int, int> qty;
  for (int x; std::cin >> x; ++qty[x]) { }
  std::vector<std::pair<int, int>> xs;
  for (const auto [a, b] : qty) {
    xs.emplace_back(b, a);
  }
  std::ranges::sort(xs, std::greater{});
  const auto tot = xs[0].second * 1LL * xs[1].second * 1LL * xs[2].second;
  Println(tot);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
