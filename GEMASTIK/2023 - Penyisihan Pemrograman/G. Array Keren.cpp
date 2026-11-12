#include <bits/stdc++.h>
#define int long long
#define endl '\n'
#define exit(x) return void(cout << x)
#define len(x) (int) x.size()
using namespace std;

// https://www.geeksforgeeks.org/prime-factorization-using-sieve-olog-n-multiple-queries/
const int MAXN = 1e7+1;
int spf[MAXN]; // smallest prime factor

void sieve(){
	spf[1] = 1;

	for(int i=2; i<MAXN; i++)
		spf[i] = i;

	for(int i=4; i<MAXN; i+=2)
		spf[i] = 2;

	for(int i=3; i*i<MAXN; i+=2){
		if(spf[i]==i){
			for(int j=i*i; j<MAXN; j+=i)
				if(spf[j]==j) spf[j] = i;
		}
	}
}

void solve(){
	int n; cin >> n;
	int a[n];
	for(auto &i:a) cin >> i;

	set<int> st;
	for(auto num:a){
		// pangkat genap => kuadrat
		// pangkat ganjil * pangkat ganjil => kuadrat

		map<int,int> factors;
		while(num > 1){
			factors[spf[num]]++;
			num /= spf[num];
		}

		int res = 1;
		for(auto [fact, exp]:factors){
			// cout << fact << ' ' << exp << endl;
			if(exp&1) res*=fact;
		}
		// cout << endl;

		st.insert(res);
	}

	if(len(st)==n) cout << -1;
	else cout << len(st)+1;
}

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	sieve();
	// int t; cin >> t; while(t--)
	solve(), cout << endl;
}