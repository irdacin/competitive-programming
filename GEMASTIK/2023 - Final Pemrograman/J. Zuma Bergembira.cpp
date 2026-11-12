#include <bits/stdc++.h>
#define int long long
#define endl '\n'
#define exit(x) return void(cout << x)
#define len(x) (int) x.size()
using namespace std;

void solve(){
	int m, n; cin >> m >> n;

	deque<char> target, destroyer;
	for(char c;m--;) cin >> c, target.push_front(c);
	for(char c;n--;) cin >> c, destroyer.push_back(c);

	while(!target.empty() && !destroyer.empty()){
		if(target.front()==destroyer.front()){
			while(!target.empty() && target.front()==destroyer.front()) target.pop_front();
			destroyer.pop_front();
		} else {
			target.push_front(destroyer.front());
			destroyer.pop_front();
		}
	}

	if(target.empty()) cout << "MENANG";
	else cout << "KALAH";
}

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	// int t; cin >> t; while(t--)
	solve(), cout << endl;
}