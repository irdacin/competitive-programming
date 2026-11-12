#include <bits/stdc++.h>
#define int long long
#define endl '\n'
#define exit(x) return void(cout << x)
#define len(x) (int) x.size()
using namespace std;

void solve(){
	int n; cin >> n;
	int a[n];
	for(auto &i:a) cin >> i;

	int cnt = 0, ans = 0;
	for(int i=n-1;i>=0;i--){
		if(ans%2==0 && a[i]==1) ans++;
		else if(ans%2==1 && a[i]==0) ans++;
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