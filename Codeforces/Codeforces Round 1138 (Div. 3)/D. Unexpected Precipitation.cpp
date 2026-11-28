#include <bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;

#ifndef ONLINE_JUDGE
void _print(bool _x) { cout << (_x ? "true" : "false"); }
template <typename T> void _print(const T& _x) {
  if constexpr (ranges::range<T> && !is_constructible_v<string, T>) {
    cout << "{ "; bool _f = 0;
    for (auto _e : _x) { cout << (_f ? ", " : (_f = 1, "")), _print(_e); } cout << " }";
  } else if constexpr (requires(T _c) { _c.empty(); _c.pop(); }) {
    cout << "{ "; bool _f = 0;
    for (auto _c = _x; !_c.empty(); _c.pop(), _f = 1) {
      cout << (_f ? ", " : "");
      if constexpr (requires{ _c.top(); }) _print(_c.top()); else _print(_c.front());
    } cout << " }";
  } else if constexpr (requires { typename tuple_size<T>::type; }) {
    cout << "("; bool _f = 0; apply([&](auto... _e) {
      ((cout << (_f ? ", " : ""), _print(_e), _f = 1), ...); }, _x
    ); cout << ")";
  } else cout << _x;
}
template <typename... T> void _dbg(const char* _names, const T&... _x) {
  cout << ">> "; stringstream _ss(_names); string _s; int _f = 0;
  ((getline(_ss >> ws, _s, ','), cout << (_f++ ? " | " : "") << _s << " = ", _print(_x)), ...);
  cout << endl << flush;
}
#define prind(...) _dbg(#__VA_ARGS__ __VA_OPT__(,) __VA_ARGS__)
#else
#define prind(...)
#endif
inline void print() { cout << endl; }
template <typename T> inline void print(T&& A) { cout << A << endl; }
template <typename T, typename... U>
inline void print(T&& A, U&&... B) { cout << A << ' '; print(B...); }
template <typename T = const char*, typename... U>
inline void prin(T&& A = "", U&&... B) { cout << A; if (sizeof...(U)) prin(B...); }
template <typename T> inline void prins(T&& A) { cout << A << ' '; }

template <typename T> bool chmax(T& A, const T& B) { return B > A ? (A = B, 1) : 0; }
template <typename T> bool chmin(T& A, const T& B) { return B < A ? (A = B, 1) : 0; }
template <typename T, int D = 1> struct vec : vector<vec<T, D - 1>> {
  using vector<vec<T, D - 1>>::vector;
  template <typename... U> vec(size_t N = 0, U... A)
    : vector<vec<T, D - 1>>(N, vec<T, D - 1>(A...)) {}
};
template <typename T> struct vec<T, 1> : vector<T> { using vector<T>::vector; };
template <typename T> using vvec = vec<T, 2>;
template <typename T> istream& operator>>(istream& is, vector<T>& _v) {
  for (auto& _x : _v) { is >> _x; } return is;
}
template <typename T> ostream& operator<<(ostream& os, const vector<T>& _v) {
  bool _f = 0; for (const auto& _x : _v) { os << (_f ? " | " : (_f = 1, "")) << _x; } return os;
}

using pii = pair<int, int>;
using iii = tuple<int, int, int>;
#define fi first
#define se second
#define emp emplace
#define eb emplace_back
#define run(...) [&](){__VA_ARGS__}()
#define all(x) (x).begin(), (x).end()
#define len(x) (int)(x).size()

const int MOD = 1e9 + 7; // 998244353;
const long long INF = 2e18;
const double EPS = 1e-9;

void solve() {
  int n; cin >> n;
  vec<int> x(n), y(n); cin >> x >> y;

  vvec<int> dp(n, 2, -1);
  vvec<bool> vis(n, 2);
  auto func = [&](auto func, int i, bool sunny) {
    if(i == n) return 0LL;

    if(vis[i][sunny]) return dp[i][sunny];
    vis[i][sunny] = true;

    int buy = func(func, i + 1, sunny) + (sunny ? x[i] - y[i] : y[i] - x[i]);
    int skip = func(func, i + 1, sunny ^ 1);
    return dp[i][sunny] = sunny ? max(buy, skip) : min(buy, skip);
  };

  int d = func(func, 0, 1);
  print(d > 0 ? "Sunny" : d < 0 ? "Aubrey" : "Draw");
}

signed main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL), cout.tie(NULL);
  // cout << fixed << setprecision(6);

  // precompute();
  int t; cin >> t; while (t--)
  solve();
}