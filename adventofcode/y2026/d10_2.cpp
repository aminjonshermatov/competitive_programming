#include <bits/stdc++.h>

#ifdef LOCAL
#include "debug.hpp"
#else
#define dbg(...) 42
#endif

static constexpr void Scan(auto&& ... args) noexcept { (std::cin >> ... >> args); }
static constexpr void Print(auto&& ... args) noexcept { ((std::cout << args << ' '), ...); }
static constexpr void Println(auto&& ... args) noexcept { Print(std::forward<decltype(args)>(args)...); std::cout << '\n'; }

static std::optional<uint64_t> SolveOne() {
  std::vector<std::string> g;
  for (std::string line; std::getline(std::cin, line) && !line.empty();) {
    g.emplace_back(line);
  }
  if (g.empty()) {
    return std::nullopt;
  }

  const int n = std::ssize(g);
  const int m = std::ssize(g[0]);
  const int cells = n * m;

  constexpr std::array kDi{0, 0, -1, +1};
  constexpr std::array kDj{-1, +1, 0, 0};
  std::array<std::vector<char16_t>, 4> to;
  for (int k = 0; k < 4; ++k) {
    to[k].resize(cells);
    for (int c = 0; c < cells; ++c) {
      const int ni = c / m + kDi[k], nj = c % m + kDj[k];
      const bool ok = 0 <= ni && ni < n && 0 <= nj && nj < m && g[ni][nj] != '#';
      to[k][c] = static_cast<char16_t>(ok ? ni * m + nj : c);
    }
  }

  constexpr int kInf = std::numeric_limits<int>::max() / 2;
  std::vector h1(cells, kInf);
  {
    std::queue<int> q;
    for (int c = 0; c < cells; ++c) {
      if (g[c / m][c % m] == 'S') {
        h1[c] = 0;
        q.push(c);
      }
    }
    while (!q.empty()) {
      const int c = q.front();
      q.pop();
      for (int k = 0; k < 4; ++k) {
        if (const int nb = to[k][c]; h1[nb] > h1[c] + 1) {
          h1[nb] = h1[c] + 1;
          q.push(nb);
        }
      }
    }
  }

  auto norm = [](std::u16string& s) {
    std::ranges::sort(s);
    s.erase(std::ranges::unique(s).begin(), s.end());
  };
  auto heur = [&](const std::u16string_view s) {
    int r = 0;
    for (const char16_t c : s) {
      r = std::max(r, h1[c]);
    }
    return r;
  };

  std::u16string start;
  for (int c = 0; c < cells; ++c) {
    if (g[c / m][c % m] == '@') {
      start.push_back(static_cast<char16_t>(c));
    }
  }
  norm(start);
  const int h0 = heur(start);
  assert(h0 < kInf);

  std::unordered_map<std::u16string, int> best{{start, 0}};
  std::vector<std::vector<std::pair<std::u16string, int>>> bucket(h0 + 1);
  bucket[h0].emplace_back(start, 0);

  for (int f = h0; f < std::ssize(bucket); ++f) {
    while (!bucket[f].empty()) {
      auto [cur, d] = std::move(bucket[f].back());
      bucket[f].pop_back();
      if (best.find(cur)->second < d) {
        continue;
      }
      if (f == d) {
        return d;
      }
      for (int k = 0; k < 4; ++k) {
        std::u16string nxt = cur;
        for (auto& c : nxt) {
          c = to[k][c];
        }
        norm(nxt);
        const int nd = d + 1;
        auto [it, inserted] = best.try_emplace(nxt, nd);
        if (!inserted) {
          if (it->second <= nd) {
            continue;
          }
          it->second = nd;
        }
        const int nf = nd + heur(nxt);
        if (nf >= std::ssize(bucket)) {
          bucket.resize(nf + 1);
        }
        bucket[nf].emplace_back(std::move(nxt), nd);
      }
    }
  }
  std::unreachable();
}

static void Solve() {
  auto tot = 1ULL;
  for (auto loc = SolveOne(); loc; loc = SolveOne()) {
    dbg(*loc);
    tot *= *loc;
  }
  Println(tot);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
