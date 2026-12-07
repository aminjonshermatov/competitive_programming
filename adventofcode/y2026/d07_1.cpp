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

template<class... Ts>
struct Overloaded : Ts... { using Ts::operator()...; };
template<class... Ts>
Overloaded(Ts...) -> Overloaded<Ts...>;

struct Simple final {
  int X = 0;
  int Y = 0;
};

struct Between final {
  std::string A;
  std::string B;
};

struct Relative final {
  int Dx = 0;
  int Dy = 0;
  std::string From;
};

using Type = std::variant<Simple, Between, Relative>;

}

static void Solve() {
  std::map<std::string, int> deg;
  std::map<std::string, std::set<std::string>> g;
  std::map<std::string, std::vector<Type>> type;

  for (std::string line; std::getline(std::cin, line) && !line.empty();) {
    std::string src;
    {
      const auto sp = line.find(' ');
      assert(sp != std::string::npos);
      assert(std::all_of(line.data(), line.data() + sp, [](const auto c) { return std::isupper(c); }));
      src = line.substr(0, sp);
      line.erase(0, sp + 1);
    }
    deg[src];
    if (line.starts_with("is at ")) {
      line.erase(0, sizeof("is at"));
      int x, y;
      const auto c = line.find(',');
      std::from_chars(line.data(), line.data() + c, x);
      std::from_chars(line.data() + c + 1, line.data() + line.size(), y);
      type[src].emplace_back(Simple{.X = x, .Y = y});
    } else if (line.starts_with("is between ")) {
      line.erase(0, sizeof("is between"));
      std::string a, b;
      auto ptr = 0;
      while (std::isupper(line[ptr]) > 0) {
        a.push_back(line[ptr++]);
      }
      assert(line.substr(ptr, 5) == " and ");
      ptr += 5;
      while (std::isupper(line[ptr]) > 0) {
        b.push_back(line[ptr++]);
      }
      g[a].emplace(src);
      g[b].emplace(src);
      deg[src] += 2;
      type[src].emplace_back(Between{.A = a, .B = b});
    } else {
      assert(line.starts_with("is "));
      line.erase(0, sizeof("is"));

      auto skipPlus = [](const char* p, const char* end) {
        return (p != end && *p == '+') ? p + 1 : p;
      };

      const char* begin = line.data();
      const char* end   = begin + line.size();

      int dx, dy;
      auto [p1, ec1] = std::from_chars(skipPlus(begin, end), end, dx);
      assert(ec1 == std::errc{} && p1 != end && *p1 == ',');

      auto [p2, ec2] = std::from_chars(skipPlus(p1 + 1, end), end, dy);
      assert(ec2 == std::errc{});

      std::string_view rest(p2, end - p2);
      assert(rest.starts_with(" from "));
      rest.remove_prefix(std::string_view{" from "}.size());

      const auto substr = rest.substr(0, rest.find(' '));
      const auto from = std::string(substr.begin(), substr.end());
      type[src].emplace_back(Relative{
        .Dx = dx, .Dy = dy, .From = from
      });
      g[from].emplace(src);
      ++deg[src];
    }
  }

  std::queue<std::string> que;
  for (const auto& [v, d] : deg) {
    if (d == 0) {
      que.emplace(v);
    }
  }
  std::map<std::string, std::pair<int, int>> pos;
  while (!que.empty()) {
    const auto v = que.front();
    que.pop();
    for (auto t : type[v]) {
      std::visit(Overloaded{
      [&](const Simple& s) {
        if (pos.contains(v)) {
          assert(pos[v].first == s.X);
          assert(pos[v].second == s.Y);
        }
        pos[v] = {s.X, s.Y};
      },
      [&](const Between& bet) {
        assert(pos.contains(bet.A));
        const auto [ax, ay] = pos[bet.A];
        assert(pos.contains(bet.B));
        const auto [bx, by] = pos[bet.B];
        auto npos = std::pair((ax + bx) / 2, (ay + by) / 2);
        if (pos.contains(v)) {
          assert(pos[v].first == npos.first);
          assert(pos[v].second == npos.second);
        }
        pos[v] = npos;
      },
      [&](const Relative& r) {
        assert(pos.contains(r.From));
        const auto [rx, ry] = pos[r.From];
        auto npos = std::pair(rx + r.Dx, ry + r.Dy);
        if (pos.contains(v)) {
          assert(pos[v].first == npos.first);
          assert(pos[v].second == npos.second);
        }
        pos[v] = npos;
      }
    }, t);
    }
    for (const auto u : g[v]) {
      if (--deg[u] == 0) {
        que.emplace(u);
      }
    }
  }
  dbg(pos);
  Println(pos["SHOVEL"].first, pos["SHOVEL"].second);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
