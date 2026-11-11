#include <bits/stdc++.h>
using namespace std;

// #define int long long
#define fastio ios_base::sync_with_stdio(false), cin.tie(NULL), cout.tie(NULL)
#define endl '\n'
#define debug(x) cout << #x << " => " << (x) << endl

template <typename T, typename U> ostream& operator<<(ostream& os, const pair<T, U>& _p) { 
  os << "(" << _p.first << ", " << _p.second << ")"; return os; 
}
template <typename T> istream& operator>>(istream& is, vector<T>& _v) {
  for (auto& _x : _v) { is >> _x; } return is;
}
template <typename Ch, typename Tr, typename Container>
basic_ostream<Ch, Tr>& operator<<(basic_ostream<Ch, Tr>& os, const Container& _c) {
  size_t _i = 0; os << "{ "; for (const auto& _x : _c) { os << (_i++ ? ", " : "") << _x; }
  return os << " }";
}
inline void print() { cout << endl; }
template <typename T = const char*, typename... U> 
inline void prin(T&& A = "", U&&... B) { cout << A; if (sizeof...(U)) prin(B...); }
template <typename T, typename... U>
inline void print(T&& A, U&&... B) { prin(A); if (sizeof...(U)) prin(' '); print(B...); }
template <typename T> inline void prinsp(T&& A, char sp = ' ') { prin(A, sp); }

template <typename T> using vec = vector<T>;
template <typename T> struct vvec : vec<vec<T>> {
  using vec<vec<T>>::vec;
  vvec(size_t N = 0, size_t M = 0, const T& _init_value = T())
    : vec<vec<T>>(N, vec<T>(M, _init_value)) {}
};
template <typename T> struct vvvec : vec<vvec<T>> {
  using vec<vvec<T>>::vec;
  vvvec(size_t N = 0, size_t M = 0, size_t K = 0, const T& _init_value = T())
    : vec<vvec<T>>(N, vvec<T>(M, K, _init_value)) {}
};

using pii = pair<int, int>;
using iii = tuple<int, int, int>;
#define fi first
#define se second
#define eb emplace_back
#define all(x) (x).begin(), (x).end()
#define len(x) (int)(x).size()

const int MOD = 1e9 + 7; // 998244353;
const int INF = 2e9;
const double EPS = 1e-9;

template <class node, class tag, bool PERSISTENT = false>
struct SegmentTree {
  struct vertex {
    int l, r;
    node d;
    tag lz;

    vertex() : l(-1), r(-1) {}
  };

  int l0, r0;
  vec<vertex> pool;

  SegmentTree(int n = 10'000'000) {
    pool.reserve(n);
  }

  int new_root(int l, int r) {
    l0 = l, r0 = r;
    pool.eb();
    return len(pool) - 1;
  }

  int new_root(const vec<node>& a) {
    l0 = 0, r0 = len(a);
    auto build = [&](auto&& build, int l, int r) -> int {
      if(l == r) return -1;
      int v = new_vertex();
      if(l + 1 == r) return pool[v].d = a[l], v;

      int mid = (l + r) / 2;
      pool[v].l = build(build, l, mid);
      pool[v].r = build(build, mid, r);
      pull(v);
      return v;
    };
    return build(build, l0, r0);
  }

  int new_vertex(const vertex& v = vertex()) {
    pool.eb(v);
    return len(pool) - 1;
  }

  int clone(int v) {
    if(v == -1) return new_vertex();
    if(PERSISTENT) return new_vertex(pool[v]);
    return v;
  }

  void apply(int v, const tag& t, int k = 1) {
    t.apply(pool[v].d, k);
    pool[v].lz.combine(t);
  }

  void push(int v, int k) {
    if(pool[v].lz.empty()) return;
    apply(pool[v].l = clone(pool[v].l), pool[v].lz, k / 2);
    apply(pool[v].r = clone(pool[v].r), pool[v].lz, (k + 1) / 2);
    pool[v].lz = tag();
  }

  void pull(int v, int k) {
    pool[v].d = merge(
      pool[v].l != -1 ? pool[pool[v].l].d : node(k / 2),
      pool[v].r != -1 ? pool[pool[v].r].d : node((k + 1) / 2)
    );
  }
  
  int update(int v, int l, int r, int pos, const tag& t) {
    v = clone(v);
    if(l + 1 == r) return apply(v, t), v;

    push(v, r - l);
    int mid = (l + r) / 2;
    if(pos < mid) pool[v].l = update(pool[v].l, l, mid, pos, t);
    else pool[v].r = update(pool[v].r, mid, r, pos, t);
    pull(v);
    return v;
  };
  
  int update(int v, int l, int r, int pl, int pr, const tag& t) {
    if(pl >= pr) return v;
    v = clone(v);
    if(l == pl && r == pr) return apply(v, t, r - l), v;
  
    push(v, r - l);
    int mid = (l + r) / 2;
    pool[v].l = update(pool[v].l, l, mid, pl, min(mid, pr), t);
    pool[v].r = update(pool[v].r, mid, r, max(pl, mid), pr, t);
    pull(v, r - l);
    return v;
  }

  node query(int v, int l, int r, int pos) {
    if(v == -1) return node();
    if(l + 1 == r) return pool[v].d;

    push(v, r - l);
    int mid = (l + r) / 2;
    if(pos < mid) return query(pool[v].l, l, mid, pos);
    else return query(pool[v].r, mid, r, pos);
  }
  
  node query(int v, int l, int r, int pl, int pr) {
    if(v == -1 || pl >= pr) return node();
    if(l == pl && r == pr) return pool[v].d;

    push(v, r - l);
    int mid = (l + r) / 2;
    return merge(query(pool[v].l, l, mid, pl, min(mid, pr)), query(pool[v].r, mid, r, max(pl, mid), pr));
  }

  int update(int root, int pos, tag t) { return update(root, l0, r0, pos, t); } // [pos]
  int update(int root, int l, int r, tag t) { return update(root, l0, r0, l, r, t); } // [l, r)
  node query(int root, int pos) { return query(root, l0, r0, pos); } // [pos]
  node query(int root, int l, int r) { return query(root, l0, r0, l, r); } // [l, r)
};

struct node {
  int val;
  int cnt;
  node(int v = 0) : val(0), cnt(v) {}

  int zero() {
    if(val != 0) return 0;
    return cnt;
  }
  
  friend node merge(const node& left, const node& right) {
    node res;
    res.val = min(left.val, right.val);
    if(res.val == left.val) res.cnt += left.cnt;
    if(res.val == right.val) res.cnt += right.cnt;
    return res;
  }
};

struct tag {
  int val;
  tag() : val(0) {}
  tag(int v) : val(v) {}

  bool empty() const {
    return val == 0;
  }

  void apply(node &x, int k) const {
    x.val += val;
    if(x.cnt == 0) x.cnt = k;
  }

  void combine(const tag& t) {
    val += t.val;
  }
};

void solve() {
  int n, m, q; cin >> n >> m >> q;
  vec<pii> a(m);
  for(auto &[l, r] : a) cin >> l >> r, l--;

  SegmentTree<node, tag> seg(4'000'001);
  auto root = seg.new_root(0, n);

  for(int t, i; q--;) {
    cin >> t >> i; i--;
    auto [l, r] = a[i];
    seg.update(root, l, r, tag(t == 1 ? 1 : -1));
    print(n - seg.query(root, 0, n).zero());
  }
}

signed main() {
  fastio;
  // cout << fixed << setprecision(6);

  // precompute();
  // int t; cin >> t; while(t--)
  solve();
}