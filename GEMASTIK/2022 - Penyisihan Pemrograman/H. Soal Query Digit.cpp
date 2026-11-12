#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define rcout(x) return void(cout << x)

template <typename T> istream& operator>>(istream& is, vector<T>& _v) { for(auto &x : _v) is >> x; return is; }
template <typename T> ostream& operator<<(ostream& os, const vector<T> _v) { int _n=_v.size(); for(int _i=0; _i<_n; _i++) os << _v[_i] << (_i==_n-1 ? '\n':' '); return os; }
template <typename T, typename U> istream& operator>>(istream& is, pair<T, U> _p) { is >> _p.first >> _p.second; return is; }
template <typename T, typename U> ostream& operator<<(ostream& os, const pair<T, U> _p) { os << _p.first << ' ' << _p.second; return os; }
template <typename T, typename U> ostream& operator<<(ostream& os, const vector<pair<T, U>> _v) { for(auto _i : _v) os << _i << endl; return os; }
template <typename T> struct vec : vector<T> { using vector<T>::vector; };
template <typename T> struct vvec : vec<vec<T>> {
	vvec(initializer_list<initializer_list<T>> _list) { for(const auto& _row : _list) this->emplace_back(_row); }
	vvec(int _n = 0, int _m = 0, const T& _init_value = T()) : vec<vec<T>>(_n, vec<T>(_m, _init_value)) {}
	friend ostream& operator<<(ostream &os, const vvec _v) { for(auto _i : _v) os << _i; return os; }
};
template <typename T> struct vvvec : vec<vvec<T>> {
	vvvec(initializer_list<initializer_list<initializer_list<T>>> _list) { for(const auto& _rows : _list) for(const auto& _row : _rows) this->emplace_back(_row); }
	vvvec(int _n = 0, int _m = 0, int _k = 0, const T& _init_value = T()) : vec<vvec<T>>(_n, vvec<T>(_m, _k, _init_value)) {}
	friend ostream& operator<<(ostream &os, const vvvec _v) { for(auto _i : _v) os << _i << endl; return os; }
};
#define eb emplace_back
#define all(x) x.begin(), x.end()
#define len(x) (int) x.size()
using pii = pair<int, int>;
using iii = tuple<int, int, int>;
#define fi first
#define se second

const int MOD = 998244353;
const int INF = 2e9;

struct SegmentTree {
	using i10 = array<int, 10>;
	int n;
	string s;
	vec<i10> tree; // save each digit mau dikali dgn apa
	vec<int> lazy;
	
	SegmentTree(string str) : n(len(str)), s(str), tree(4 * n), lazy(4 * n) {
		build(0, n - 1);
	}

	i10 merge(i10 left, i10 right){
		i10 res;
		for(int i = 0; i < 10; i++)
			res[i] = (left[i] + right[i]) % MOD; // remember sifat distributif
		return res;
	}

	void build(int left, int right, int index = 0){
		if(left == right){
			tree[index][s[left] - '0'] = binpow(10, n - left - 1);
			return;
		}

		int mid = (left + right) / 2;
		build(left, mid, 2 * index + 1);
		build(mid + 1, right, 2 * index + 2);
		tree[index] = merge(tree[2 * index + 1], tree[2 * index + 2]);
	}

	void propagate(int left, int right, int index){
		i10 cur = tree[index];
		for(int i = 0; i < 10; i++){
			int now = (i + lazy[index]) % 10; // add each digit with new value (disini lazy)
			cur[now] = tree[index][i]; // move the digit (sblmnya digit itu mau dikali dgn apa)
		}
		tree[index] = cur;
		
		if(left != right){
			(lazy[2 * index + 1] += lazy[index]) %= 10;
			(lazy[2 * index + 2] += lazy[index]) %= 10;
		}
		lazy[index] = 0;
	}

	void update(int l, int r, int val){
		update(0, n - 1, 0, l - 1, r - 1, val);
	}

	void update(int left, int right, int index, int l, int r, int val){
		if(lazy[index]) propagate(left, right, index);
		if(l > right || r < left || left > right) return;
		if(l <= left && right <= r){
			(lazy[index] += val) %= 10; // store new value in lazy
			propagate(left, right, index);
			return;
		}

		int mid = (left + right) / 2;
		update(left, mid, 2 * index + 1, l, r, val);
		update(mid + 1, right, 2 * index + 2, l, r, val);
		tree[index] = merge(tree[2 * index + 1], tree[2 * index + 2]);
	}

	int binpow(int a, int k){
		if(k == 0) return 1;
		int res = binpow(a * a % MOD, k >> 1);
		return res * (k & 1 ? a : 1) % MOD; 
	}

	int query(int l, int r){
		i10 res = query(0, n - 1, 0, l - 1, r - 1);
		int ret = 0;
		for(int i = 0; i < 10; i++){
			(ret += i * res[i]) %= MOD; // dikali dgn digitnya
		}
		(ret *= binpow(binpow(10, n - r), MOD - 2)) %= MOD; // buang 0 yg ga kepake dgn dibagi 10 ** (n - r)
		return ret;
	}

	i10 query(int left, int right, int index, int l, int r){
		if(lazy[index]) propagate(left, right, index);
		if(l > right || r < left || left > right) return {0};
		if(l <= left && right <= r){
			return tree[index];
		}

		int mid = (left + right) / 2;
		return merge(query(left, mid, 2 * index + 1, l, r), query(mid + 1, right, 2 * index + 2, l, r));
	}
};

void solve(){
	int n, q; cin >> n >> q;
	string s; cin >> s;

	SegmentTree seg(s);
	for(int type, l, r, k; q--;){
		cin >> type >> l >> r;
		if(type == 1) cin >> k, seg.update(l, r, k);
		else cout << seg.query(l, r) << endl;
	}
}

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	// int t; cin >> t; while(t--)
	// solve(), cout << endl;
	solve();
}