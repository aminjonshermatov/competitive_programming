#include <bits/stdc++.h>

#include "stress/utils.hpp"

#ifdef LOCAL
#include "debug.hpp"
#else
#define dbg(...) 42
#endif

static constexpr void Scan(auto&& ... args) noexcept { (std::cin >> ... >> args); }
static constexpr void Print(auto&& ... args) noexcept { ((std::cout << args << ' '), ...); }
static constexpr void Println(auto&& ... args) noexcept { Print(std::forward<decltype(args)>(args)...); std::cout << '\n'; }

static std::string Slow(std::string s, const int start, const int len) {
  for (int n = 1; start + len > s.size(); ++n) {
    auto sub = s.substr(n - 1, n);
    std::ranges::reverse(sub);
    s.append(sub);
  }
  return s.substr(start - 1, len);
}

static std::string Fast(const std::string& s, const int start, const int len) {
  std::string ret;
  for (auto i = 0; i < len; ++i) {
    constexpr int64_t kOffset = 100000000000000;
    int64_t lo = -1, hi = 1e9;
    while (hi - lo > 1) {
      const auto mid = std::midpoint(lo, hi);
      (kOffset + start + i - 1 < s.size() + mid * (mid + 1) / 2 ? hi : lo) = mid;
    }

    auto pos = kOffset + start + i - 1;
    for (int64_t clen = s.size() + hi * (hi + 1) / 2, n = hi; n > 0; --n) {
      if (clen - n <= pos && pos < clen) {
        const auto pf = clen - pos - 1;
        pos = n - 1 + pf;
      }
      clen -= n;
    }
    assert(pos < s.size());
    ret.push_back(s[pos]);
  }
  return ret;
}

static void Solve() {
  {
    std::string s;
    int64_t start, len;
    Scan(s, start, len);
    const auto x = Fast(s, start, len);
    dbg(x);
    exit(1);
  }
#ifdef READY
    std::string s;
    int64_t start, len;
    Scan(s, start, len);
#endif

  constexpr std::size_t kIters = 1e6;
  for ([[maybe_unused]] std::size_t _ = 0; _ < kIters; ++_) {
    const int start = utils::RandomInt(5, 15);
    const int len = utils::RandomInt(5, 10);
    const std::string s = utils::RandomString(10, 'a', 'z');

    auto sl = Slow(s, start, len);
    auto fs = Fast(s, start, len);

    if (sl != fs) {
      dbg(s,start,len);
      dbg(sl);
      dbg(fs);
    }
    assert(sl == fs);
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
