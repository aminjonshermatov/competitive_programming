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

  std::vector pf(n, std::array{0, 0, 0});
  for (int i = 0; i < n; ++i) {
    if (i > 0) {
      pf[i] = pf[i - 1];
    }
    ++pf[i][s[i] - 'A'];
  }
  auto ok = [&](const int l, const int r) {
    auto f = true;
    f &= pf[r][0] > (l > 0 ? pf[l - 1][0] : 0);
    f &= pf[r][1] > (l > 0 ? pf[l - 1][1] : 0);
    f &= pf[r][2] > (l > 0 ? pf[l - 1][2] : 0);
    return f;
  };
  auto tot = 0LL;
  for (int i = 0, j = 0, k = 0; i + 2 < n; ++i) {
    if (!ok(0, i)) {
      continue;
    }
    j = std::max(j, i + 1);
    while (j < n && !ok(i + 1, j)) {
      ++j;
    }
    if (j >= n) {
      break;
    }
    k = std::max(k, j + 1);
    if (!ok(k, n - 1)) {
      break;
    }
    while (k + 1 < n && ok(k + 1, n - 1)) {
      ++k;
    }
    tot += k - j;
  }
  Println(tot);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
