#include <bits/stdc++.h>
#define int long long
#define endl '\n'
#define exit(x) return void(cout << x)
#define len(x) (int) x.size()
using namespace std;

void solve(){
	int n, m, k;
	cin >> n >> m >> k;

	pair<int,int> a[n];
	for(auto &[nilai, kode]:a) cin >> nilai;
	for(auto &[nilai, kode]:a) cin >> kode, kode--;

	vector<int> peserta[m];
	for(auto [nilai, kode]:a) peserta[kode].push_back(nilai);

	for(auto &p:peserta) sort(p.begin(), p.end(), greater<>());
	// for(auto &p:peserta) {for(auto &i:p) cout << i << ' '; cout << endl;}

	int ans = m; // semua kota dpt minimal 1
	for(int p; k--;){
		cin >> p;
		auto [curNilai, kode] = a[p-1];
		
		// if the current nilai is not the maximum value at that kode
		if(curNilai != peserta[kode].front()) ans++;
	}

	cout << ans;
}

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	// int t; cin >> t; while(t--)
	solve(), cout << endl;
}