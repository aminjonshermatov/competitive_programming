#include <bits/stdc++.h>

#ifdef LOCAL
#include "debug.hpp"
#else
#define dbg(...) 42
#endif

static constexpr void Scan(auto&& ... args) noexcept { (std::cin >> ... >> args); }
static constexpr void Print(auto&& ... args) noexcept { ((std::cout << args << ' '), ...); }
static constexpr void Println(auto&& ... args) noexcept { Print(std::forward<decltype(args)>(args)...); std::cout << '\n'; }

static auto Parse() {
  std::string line;
  std::getline(std::cin, line);
  std::vector<std::string> tokens;
  for (auto pos = 0; pos < line.size();) {
    int nxt = line.find(' ', pos);
    if (nxt == std::string::npos) {
      nxt = line.size();
    }
    tokens.emplace_back(line.substr(pos, nxt - pos));
    pos = nxt + 1;
  }
  return tokens;
}

static int Convert(const int x, const int base) {
  auto ret = 0;
  for (auto tmp = x, p10 = 1; tmp > 0; p10 *= 10) {
    const auto [q, r] = std::div(tmp, base);
    ret += p10 * r;
    tmp = q;
  }
  return ret;
}

static int Op(int x, const std::string_view t) {
  if (t == "[bksp]") {
    return x / 10;
  }
  if (t == "[oct]") {
    return Convert(x, 8);
  }
  if (t[1] == '*') {
    int y;
    std::from_chars(t.data() + 2, t.data() + t.size() - 1, y);
    return x * y;
  }
  if (t[1] == '/') {
    int y;
    std::from_chars(t.data() + 2, t.data() + t.size() - 1, y);
    return x / y;
  }
  if (const int pos = t.find("->"); pos != std::string::npos) {
    int from, to;
    std::from_chars(t.data() + 1, t.data() + pos, from);
    std::from_chars(t.data() + pos + 2, t.data() + t.size() - 1, to);
    auto s = std::to_string(x);
    for (auto& c : s) {
      if (c - '0' == from) {
        c = to + '0';
      }
    }
    return std::stoi(s);
  }
  for (int i = 1; i < std::ssize(t) - 1; ++i) {
    x = x * 10 + t[i] - '0';
  }
  return x;
}

constexpr static bool Ok(const int x) {
  return x / 10 / 10 / 10 / 10 == 0;
}

static void Solve() {
  const auto ts = Parse();
  std::set dp = {0};
  for (auto any = true; any;) {
    auto ndp = dp;
    any = false;
    for (const auto x : dp) {
      for (const auto& t : ts) {
        if (const auto y = Op(x, t); Ok(y)) {
          any |= ndp.emplace(y).second;
        }
      }
    }
    std::swap(dp, ndp);
  }
  Println(std::ranges::fold_left(dp, 0, std::plus{}));
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
