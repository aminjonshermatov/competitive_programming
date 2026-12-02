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
  std::string s;
  Scan(s);

  std::map<char, int> ord;
  ord['r'] = 5;
  ord['v'] = 4;
  ord['b'] = 3;
  ord['g'] = 2;
  ord['y'] = 1;
  ord['o'] = 0;
  std::ranges::sort(s, [&](const char a, const char b) {
    return ord[a] > ord[b];
  });

  std::string kS;
  for (int _ = 0; _ < s.size(); ++_) {
    kS.append("roygbv");
  }

  auto tot = 0;
  for (auto prv = 0; const auto c : s) {
    auto nxt = prv + 1;
    while (nxt < ssize(kS) && kS[nxt] != c) {
      ++nxt;
    }
    tot += nxt - std::exchange(prv, nxt);
  }
  Println(tot);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
