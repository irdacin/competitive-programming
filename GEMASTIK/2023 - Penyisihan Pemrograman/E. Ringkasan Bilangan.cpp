#include <bits/stdc++.h>
#define int long long
#define endl '\n'
#define exit(x) return void(cout << x)
#define len(x) (int) x.size()
using namespace std;

void solve(){
	int n; cin >> n;
	vector<int> a(n);
	for(auto &i:a) cin >> i;

	set<int> tmp;
	while(!a.empty()){
		tmp.insert(a.back());
		a.pop_back();
	}

	for(auto i:tmp) a.push_back(i);
	sort(a.begin(), a.end());

	for(int i=0; i<len(a); i++){
		int cur = a[i];
		for(; i<n-1 && a[i+1]-a[i]==1; i++);

		if(cur==a[i]) cout << cur;
		else cout << cur << '-' << a[i];

		if(i!=len(a)-1) cout << ',';
	}
}

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	// int t; cin >> t; while(t--)
	solve(), cout << endl;
}