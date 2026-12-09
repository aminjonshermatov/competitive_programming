#include <bits/stdc++.h>

#ifdef LOCAL
#include "debug.hpp"
#else
#define dbg(...) 42
#endif

static constexpr void Scan(auto&& ... args) noexcept { (std::cin >> ... >> args); }
static constexpr void Print(auto&& ... args) noexcept { ((std::cout << args << ' '), ...); }
static constexpr void Println(auto&& ... args) noexcept { Print(std::forward<decltype(args)>(args)...); std::cout << '\n'; }

// actually - AI has solved this
namespace {

constexpr int kDi[4] = {0, 0, -1, +1};
constexpr int kDj[4] = {-1, +1, 0, 0};
enum : int8_t { Unk, On, Off };

int TileMask(const char c) {
  switch (c) {
    case '|': return 4 | 8;
    case '-': return 1 | 2;
    case 'F': return 8 | 2;
    case '7': return 8 | 1;
    case 'L': return 4 | 2;
    case 'J': return 4 | 1;
    default:;
  }
  return 0;
}
int MaskCost(const int mask) {
  switch (mask) {
    case 12: return 2;   // |
    case 3:  return 3;   // -
    case 10: return 5;   // F
    case 9:  return 7;   // 7
    case 6:  return 11;  // L
    case 5:  return 13;  // J
    default:;
  }
  assert(false);
  return 0;
}

struct State {
  std::vector<std::array<int8_t, 4>> e;
  std::vector<int> end;
  int onCount = 0;
};

struct Solver {
  std::vector<std::string> g;
  int n = 0, m = 0, N = 0;

  bool Free(const int i, const int j) const {
    return 0 <= i && i < n && 0 <= j && j < m && g[i][j] != '#';
  }
  int Nb(const int c, const int d) const {
    const int i = c / m + kDi[d], j = c % m + kDj[d];
    return Free(i, j) ? i * m + j : -1;
  }
  static int Deg(const State& s, const int c) {
    return std::ranges::count(s.e[c], On);
  }

  bool Set(State& s, const int c, const int d, const int8_t v, std::vector<int>& q) const {
    if (s.e[c][d] == v) { return true; }
    if (s.e[c][d] != Unk) { return false; }
    const int b = Nb(c, d);
    if (b < 0) { return v == Off; }
    if (v == On && (Deg(s, c) == 2 || Deg(s, b) == 2)) { return false; }

    s.e[c][d] = v;
    s.e[b][d ^ 1] = v;
    q.push_back(c);
    q.push_back(b);
    if (v == Off) { return true; }

    ++s.onCount;
    const int ea = s.end[c], eb = s.end[b];
    if (ea == b) { return s.onCount == N; }
    s.end[ea] = eb;
    s.end[eb] = ea;
    if (s.onCount + 1 < N) {
      for (int dd = 0; dd < 4; ++dd) {
        if (Nb(ea, dd) == eb && s.e[ea][dd] == Unk && !Set(s, ea, dd, Off, q)) {
          return false;
        }
      }
    }
    return true;
  }

  bool Propagate(State& s, std::vector<int>& q) const {
    while (!q.empty()) {
      const int c = q.back();
      q.pop_back();
      const int on = Deg(s, c);
      const int unk = std::ranges::count(s.e[c], Unk);
      if (on > 2 || on + unk < 2) { return false; }
      if (unk == 0) { continue; }
      int8_t v = Unk;
      if (on == 2) { v = Off; }
      else if (on + unk == 2) { v = On; }
      if (v == Unk) { continue; }
      for (int d = 0; d < 4; ++d) {
        if (s.e[c][d] == Unk && !Set(s, c, d, v, q)) { return false; }
      }
    }
    return true;
  }

  bool Dfs(State& s) const {
    int best = -1, bestScore = INT_MAX;
    for (int c = 0; c < n * m; ++c) {
      if (!Free(c / m, c % m)) { continue; }
      const int unk = std::ranges::count(s.e[c], Unk);
      if (unk == 0) { continue; }
      const int score = (Deg(s, c) == 1 ? 0 : 10) + unk;
      if (score < bestScore) { bestScore = score; best = c; }
    }
    if (best < 0) { return s.onCount == N; }

    for (int d = 0; d < 4; ++d) {
      if (s.e[best][d] != Unk) { continue; }
      State t = s;
      std::vector<int> q;
      if (Set(t, best, d, On, q) && Propagate(t, q) && Dfs(t)) {
        s = std::move(t);
        return true;
      }
    }
    return false;
  }
};

}  // namespace

static void Solve() {
  Solver sv;
  for (std::string line; std::getline(std::cin, line) && !line.empty();) {
    sv.g.emplace_back(line);
  }
  sv.n = std::ssize(sv.g);
  sv.m = std::ssize(sv.g[0]);
  const int n = sv.n, m = sv.m;

  State s;
  s.e.assign(n * m, {Unk, Unk, Unk, Unk});
  s.end.resize(n * m);
  std::iota(s.end.begin(), s.end.end(), 0);

  std::vector<int> q;
  for (int c = 0; c < n * m; ++c) {
    if (!sv.Free(c / m, c % m)) { continue; }
    ++sv.N;
    for (int d = 0; d < 4; ++d) {
      if (sv.Nb(c, d) < 0) { s.e[c][d] = Off; }
    }
  }
  bool okInit = true;
  for (int c = 0; c < n * m && okInit; ++c) {
    const int mask = TileMask(sv.g[c / m][c % m]);
    if (mask == 0) { continue; }  // '.', '#'
    for (int d = 0; d < 4 && okInit; ++d) {
      okInit = sv.Set(s, c, d, (mask >> d & 1) ? On : Off, q);
    }
  }
  for (int c = 0; c < n * m; ++c) {
    if (sv.Free(c / m, c % m)) { q.push_back(c); }
  }
  assert(okInit && sv.Propagate(s, q));
  assert(sv.Dfs(s));

  long long tot = 0;
  for (int c = 0; c < n * m; ++c) {
    if (!sv.Free(c / m, c % m)) { continue; }
    int mask = 0;
    for (int d = 0; d < 4; ++d) {
      if (s.e[c][d] == On) { mask |= 1 << d; }
    }
    tot += MaskCost(mask) * (1 + c / m + 1000LL * (c % m));
  }
  Println(tot);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Solve();
}
