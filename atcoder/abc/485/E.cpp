#include <bits/stdc++.h>

#ifdef LOCAL
#include "debug.hpp"
#else
#define dbg(...) 42
#endif

static constexpr void Scan(auto&& ... args) noexcept { (std::cin >> ... >> args); }
static constexpr void Print(auto&& ... args) noexcept { ((std::cout << args << ' '), ...); }
static constexpr void Println(auto&& ... args) noexcept { Print(std::forward<decltype(args)>(args)...); std::cout << '\n'; }

namespace {

constexpr auto kInf = std::numeric_limits<int>::max() / 2;

struct Info final {
  int W = kInf;
  int C = -1;
};

}

static void Solve() {
  int n, m;
  Scan(n, m);
  std::vector<std::vector<std::pair<int, int>>> g(n);
  for (int i = 0; i < m; ++i) {
    int u, v, c;
    Scan(u, v, c);
    g[u - 1].emplace_back(v - 1, c);
  }
  std::vector<std::array<Info, 2>> dist(n);
  using T = std::tuple<int, int, int>;
  auto pq = std::priority_queue<T, std::vector<T>, std::greater<T>>();
  pq.emplace(0, 0, n);
  dist[0][0] = {0, n};
  while (!pq.empty()) {
    const auto [d, v, c] = pq.top();
    pq.pop();
    for (const auto [u, cc] : g[v]) {
      if (c == cc) {
        continue;
      }
      if (dist[u][0].C == cc) {
        if (d + 1 < dist[u][0].W) {
          dist[u][0].W = d + 1;
          pq.emplace(d + 1, u, cc);
        }
      } else if (dist[u][1].C == cc) {
        if (d + 1 < dist[u][1].W) {
          dist[u][0].W = d + 1;
          pq.emplace(d + 1, u, cc);
        }
      } else {
        auto info = Info{.W = d + 1, .C = cc};
        for (int i = 0; i < 2; ++i) {
          if (info.W < dist[u][i].W) {
            std::swap(dist[u][i], info);
          }
        }
        if (info.W > d + 1) {
          pq.emplace(d + 1, u, cc);
        }
      }
    }
  }
  auto d = std::min(dist[n - 1][0].W, dist[n - 1][1].W);
  Println(d == kInf ? -1 : d);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
