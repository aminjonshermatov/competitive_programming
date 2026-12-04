#include <bits/stdc++.h>

#ifdef LOCAL
#include "debug.hpp"
#else
#define dbg(...) 42
#endif

static constexpr void Scan(auto&& ... args) noexcept { (std::cin >> ... >> args); }
static constexpr void Print(auto&& ... args) noexcept { ((std::cout << args << ' '), ...); }
static constexpr void Println(auto&& ... args) noexcept { Print(std::forward<decltype(args)>(args)...); std::cout << '\n'; }

static int Solve(const std::string_view s) {
  for (int w = 1; w <= std::ssize(s); ++w) {
    auto ok = true;
    std::vector<std::optional<char>> what(w);
    for (int i = 0; i < std::ssize(s); ++i) {
      if (s[i] == '?') {
        continue;
      }
      if (const int j = i % w; what[j]) {
        ok &= *what[j] == s[i];
      } else {
        what[j] = s[i];
      }
    }
    if (ok) {
      return w;
    }
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  auto tot = 0;
  for (std::string line; std::getline(std::cin, line) && !line.empty();) {
    tot += Solve(line);
  }
  Println(tot);
}
