#include <bits/stdc++.h>
#define int long long
#define endl '\n'
#define exit(x) return void(cout << x)
#define len(x) (int) x.size()
using namespace std;

void solve(){
	int a, b, c, d;
	cin >> a >> b >> c >> d;
	int left=a*d, right=b*c;
	if(left==right) cout << "sama";
	else if(left>right) cout << "lebih besar";
	else cout << "lebih kecil";
}

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	// int t; cin >> t; while(t--)
	solve(), cout << endl;
}