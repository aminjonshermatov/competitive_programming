#include <bits/stdc++.h>

#ifdef LOCAL
#include "debug.hpp"
#else
#define dbg(...) 42
#endif

static constexpr void Scan(auto&& ... args) noexcept { (std::cin >> ... >> args); }
static constexpr void Print(auto&& ... args) noexcept { ((std::cout << args << ' '), ...); }
static constexpr void Println(auto&& ... args) noexcept { Print(std::forward<decltype(args)>(args)...); std::cout << '\n'; }

template <typename Info>
class FenwickTree {
public:
  FenwickTree() = default;
  explicit FenwickTree(const int n) {
    Init(std::vector(n, Info{}));
  }
  FenwickTree(const int n, const Info& info) {
    Init(std::vector(n, info));
  }
  template<typename U>
  explicit FenwickTree(const std::vector<U>& as) {
    std::vector<Info> init(as.size());
    std::ranges::generate(init, [id = std::size_t{0}, &as]() mutable {
      return Info{as[id++]};
    });
    Init(init);
  }

  auto Init(const std::vector<Info>& init) {
    N_ = static_cast<int>(init.size());
    Bit_.assign(N_, Info{});
    for (int i = 0; i < N_; ++i) {
      Modify(i, init[i]);
    }
  }

  auto Modify(const int idx, const Info& val) {
    for (auto id = idx; id < N_; id = id | (id + 1)) {
      Bit_[id] = Bit_[id] + val;
    }
  }

  auto Query(const int idx) const -> Info {
    return Query(idx, idx + 1);
  }

  // [l, r)
  auto Query(const int l, const int r) const -> Info {
    return QueryImpl(r - 1) - QueryImpl(l - 1);
  }

private:
  auto QueryImpl(const int idx) const -> Info {
    auto ret = Info{};
    for (auto id = idx; id >= 0; id = (id & (id + 1)) - 1) {
      ret = ret + Bit_[id];
    }
    return ret;
  }

private:
  int N_{0};
  std::vector<Info> Bit_;
};

static void Solve() {
  int n;
  int64_t k;
  Scan(n, k);
  std::vector as(n + 1, 0);
  for (int i = 1; i <= n; ++i) {
    Scan(as[i]);
  }
  // (pf[r]-pf[l-1])/(r-(l-1)) <= X
  // - (pf[r]-pf[l-1])/(r-(l-1)) < X + 1
  // pf[r]-X*r <= pf[l-1]-X*(l-1)
  std::vector pf(n + 1, 0LL);
  for (int i = 1; i <= n; ++i) {
    pf[i] = pf[i - 1] + as[i];
  }
  std::vector<int64_t> all(n + 1);
  auto can = [&](const int64_t x) {
    auto ptr = 0;
    for (int i = 0; i <= n; ++i) {
      all[ptr++] = pf[i] - (x + 1) * i;
    }
    std::stable_sort(all.begin(), all.begin() + ptr);
    const int m = std::unique(all.begin(), all.begin() + ptr) - all.begin();

    auto lb = [&](const int pos) -> int {
      const auto v = pf[pos] - (x + 1) * pos;
      return std::lower_bound(all.begin(), all.begin() + m, v) - all.begin();
    };

    FenwickTree<int> ft(m);
    ft.Modify(lb(0), +1);
    auto loc = 0LL;
    for (int i = 1; i <= n; ++i) {
      loc += ft.Query(lb(i) + 1, m);
      ft.Modify(lb(i), +1);
    }
    return loc >= k;
  };

  int64_t lo = -1, hi = std::ranges::max(as);
  while (hi - lo > 1) {
    const auto mid = std::midpoint(lo, hi);
    (can(mid) ? hi : lo) = mid;
  }
  Println(hi);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
