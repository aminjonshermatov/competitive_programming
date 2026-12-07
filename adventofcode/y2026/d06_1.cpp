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
  std::map<int, std::set<int>> g;
  std::map<int, int> deg;
  for (std::string line; std::getline(std::cin, line) && !line.empty(); ) {
    const auto dPos = line.find('-');
    assert(dPos != std::string::npos);
    int from;
    std::from_chars(line.data(), line.data() + dPos, from);
    for (auto pos = dPos + 1; pos < line.size();) {
      const auto nxt = std::min(line.find(',', pos), line.size());
      int to;
      std::from_chars(line.data() + pos, line.data() + nxt, to);
      pos = nxt + 1;
      g[from].emplace(to);
      g[to].emplace(from);
      ++deg[from]; ++deg[to];
    }
  }

  dbg(g);
  std::set<int> que;
  for (const auto& [u, vs] : g) {
    if (vs.size() <= 3) {
      que.emplace(u);
      deg[u] = -1;
    }
  }
  dbg(que);
  while (que.size() > 1) {
    std::map<int, int> nque;
    for (const auto u : que) {
      for (const auto v : g[u]) {
        if (!que.contains(v) && deg[v] == 4) {
          ++nque[v];
        }
      }
      deg[u] = -1;
    }
    que.clear();
    for (const auto [u, d] : nque) {
      deg[u] -= d;
      que.emplace(u);
    }
  }
  assert(std::ranges::count(deg | std::ranges::views::values, 0) == 1);
  Println(*que.begin());
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
