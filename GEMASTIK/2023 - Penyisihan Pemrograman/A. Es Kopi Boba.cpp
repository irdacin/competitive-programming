#include <bits/stdc++.h>
#define int long long
#define endl '\n'
#define exit(x) return void(cout << x)
#define len(x) (int) x.size()
using namespace std;

void solve(){
	int n; cin >> n;
	int v[n];
	for(auto &i:v) cin >> i;

	int mn = INT_MAX, mx=INT_MIN;
	for(auto i:v){
		mn = min(mn, i);
		mx = max(mx, i);
	}

	// all the same
	if(mn==mx) exit("SESUAI");
	
	int gelas = (mn + mx)/2;


	int idx1 = 0, idx2 = 0;
	for(;v[idx1]!=mn; idx1++);
	for(;v[idx2]!=mx; idx2++);

	// try make all to same
	int need = gelas-mn;
	v[idx1] += need;
	v[idx2] -= need;

	for(auto i:v){
		int dif = abs(i-gelas);

		if(dif!=0) exit("TIDAK SESUAI");
	}


	cout << need << ' ';
	cout << idx2+1 << ' ' << idx1+1;
}

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	// int t; cin >> t; while(t--)
	solve(), cout << endl;
}