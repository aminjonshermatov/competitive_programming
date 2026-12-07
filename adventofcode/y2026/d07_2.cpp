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

struct Reflect final {
  std::string Center;
  std::string Oth;
};

using Type = std::variant<Simple, Between, Relative, Reflect>;

}

static void Solve() {
  std::map<std::string, std::set<std::string>> g;
  std::map<std::string, std::vector<Type>> types;

  for (std::string line; std::getline(std::cin, line) && !line.empty();) {
    std::string src;
    {
      const auto sp = line.find(' ');
      assert(sp != std::string::npos);
      assert(std::all_of(line.data(), line.data() + sp, [](const auto c) { return std::isupper(c); }));
      src = line.substr(0, sp);
      line.erase(0, sp + 1);
    }
    if (line.starts_with("is at ")) {
      line.erase(0, sizeof("is at"));
      int x, y;
      const auto c = line.find(',');
      std::from_chars(line.data(), line.data() + c, x);
      std::from_chars(line.data() + c + 1, line.data() + line.size(), y);
      types[src].emplace_back(Simple{.X = x, .Y = y});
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
      types[src].emplace_back(Between{.A = a, .B = b});

      types[a].emplace_back(Reflect{.Center = src, .Oth = b});
      g[src].emplace(a);
      g[b].emplace(a);

      types[b].emplace_back(Reflect{.Center = src, .Oth = a});
      g[src].emplace(b);
      g[a].emplace(b);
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

      types[src].emplace_back(Relative{.Dx = dx, .Dy = dy, .From = from});
      g[from].emplace(src);

      types[from].emplace_back(Relative{.Dx = -dx, .Dy = -dy, .From = src});
      g[src].emplace(from);
    }
  }

  std::queue<std::string> que;
  std::map<std::string, std::pair<int, int>> pos;
  auto assign = [&](const std::string& v, std::pair<int, int> p) {
    if (const auto it = pos.find(v); it != pos.end()) {
      assert(it->second == p);
      return;
    }
    pos.emplace(v, p);
    que.emplace(v);
  };

  for (const auto& [v, ts] : types) {
    for (const auto& t : ts) {
      if (const auto* s = std::get_if<Simple>(&t)) {
        assign(v, {s->X, s->Y});
      }
    }
  }
  while (!que.empty()) {
    const auto v = que.front();
    que.pop();
    for (const auto& u : g[v]) {
      if (pos.contains(u)) {
        continue;
      }
      for (const auto& t : types[u]) {
        std::visit(Overloaded{
          [&](const Simple&) {},
          [&](const Between& bet) {
            const auto ia = pos.find(bet.A);
            const auto ib = pos.find(bet.B);
            if (ia == pos.end() || ib == pos.end()) {
              return;
            }
            const auto [ax, ay] = ia->second;
            const auto [bx, by] = ib->second;
            assign(u, {(ax + bx) / 2, (ay + by) / 2});
          },
          [&](const Relative& r) {
            const auto it = pos.find(r.From);
            if (it == pos.end()) {
              return;
            }
            const auto [rx, ry] = it->second;
            assign(u, {rx + r.Dx, ry + r.Dy});
          },
          [&](const Reflect& r) {
            const auto ic = pos.find(r.Center);
            const auto io = pos.find(r.Oth);
            if (ic == pos.end() || io == pos.end()) {
              return;
            }
            const auto [cx, cy] = ic->second;
            const auto [ox, oy] = io->second;
            assign(u, {2 * cx - ox, 2 * cy - oy});
          }
        }, t);
      }
    }
  }

  std::vector<std::string> unk;
  std::map<std::string, int> id;
  for (const auto& v : types | std::views::keys) {
    if (!pos.contains(v)) {
      id[v] = std::ssize(unk);
      unk.push_back(v);
    }
  }
  const int n = std::ssize(unk);

  if (n > 0) {
    std::vector<std::vector<long double>> rows;
    auto addEq = [&](std::initializer_list<std::pair<const std::string*, long double>> terms,
                     long double rx, long double ry) {
      std::vector<long double> row(n + 2, 0);
      bool any = false;
      for (const auto& [name, k] : terms) {
        if (const auto it = pos.find(*name); it != pos.end()) {
          rx -= k * it->second.first;
          ry -= k * it->second.second;
        } else {
          row[id.at(*name)] += k;
          any = true;
        }
      }
      if (any) {
        row[n] = rx;
        row[n + 1] = ry;
        rows.push_back(std::move(row));
      }
    };

    for (const auto& [v, ts] : types) {
      for (const auto& t : ts) {
        if (const auto* b = std::get_if<Between>(&t)) {
          addEq({{&v, 2}, {&b->A, -1}, {&b->B, -1}}, 0, 0);
        } else if (const auto* r = std::get_if<Relative>(&t)) {
          addEq({{&v, 1}, {&r->From, -1}}, r->Dx, r->Dy);
        }
      }
    }

    constexpr long double kEps = 1e-9L;
    const int m = std::ssize(rows);
    std::vector where(n, -1);
    for (int c = 0, r = 0; c < n && r < m; ++c) {
      int best = r;
      for (int i = r; i < m; ++i) {
        if (std::fabs(rows[i][c]) > std::fabs(rows[best][c])) {
          best = i;
        }
      }
      if (std::fabs(rows[best][c]) < kEps) {
        continue;
      }
      std::swap(rows[r], rows[best]);
      const auto p = rows[r][c];
      for (auto& x : rows[r]) {
        x /= p;
      }
      for (int i = 0; i < m; ++i) {
        if (i == r || std::fabs(rows[i][c]) < kEps) {
          continue;
        }
        const auto k = rows[i][c];
        for (int j = 0; j < n + 2; ++j) {
          rows[i][j] -= k * rows[r][j];
        }
      }
      where[c] = r++;
    }

    for (int c = 0; c < n; ++c) {
      if (where[c] < 0) {
        continue;
      }
      const auto& row = rows[where[c]];
      bool determined = true;
      for (int j = 0; j < n; ++j) {
        if (j != c && std::fabs(row[j]) > kEps) {
          determined = false;
          break;
        }
      }
      if (determined) {
        pos[unk[c]] = {static_cast<int>(std::llround(row[n])),static_cast<int>(std::llround(row[n + 1]))};
      }
    }

    for (const auto& v : unk) {
      if (!pos.contains(v)) {
        dbg(v);
      }
    }
  }
  dbg(pos["X"].first, pos["X"].second);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
