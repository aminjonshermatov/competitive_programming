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
  std::string s;
  Scan(n, s);

  const auto ones = std::ranges::count(s, '1');
  auto tot = n;
  for (int i = 0, z = 0; i < n; ++i) {
    if (i >= ones) {
      z -= s[i - ones] == '0';
    }
    z += s[i] == '0';
    if (i + 1 >= ones) {
      tot = std::min(tot, z);
    }
  }
  Println(tot);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
