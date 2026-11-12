#include <bits/stdc++.h>
#define int long long
#define endl '\n'
#define exit(x) return void(cout << x)
#define len(x) (int) x.size()
using namespace std;

void solve(){
	string tabel1[4][4] = {
		{"AB","DC","CC","CB"},
		{"CA","DA","CD","DD"},
		{"BC","AA","BA","DB"},
		{"BD","AD","BB","AC"},
	};
	string tabel2[4][4] = {
		{"CD","BB","AC","CC"},
		{"CB","DB","AD","DD"},
		{"DA","DC","BC","BD"},
		{"AA","BA","CA","AB"}
	};

	string s; cin >> s;

	for(int i=0; i<len(s); i+=2){
		string cur = {s[i], s[i+1]};

		int row = 0, col = 0;
		bool flag = false;
		for(;row<4 && !flag; row++) 
			for(col=0; col<4 && !flag; col++) if(tabel2[row][col]==cur) flag=true;
		--row, --col;
		// cout << row << ' ' << col; 

		row+='A', col+='A';
		cur = {(char)row, (char)col};
		// cout << cur;

		row = 0, col = 0;
		flag = false;
		for(;row<4 && !flag; row++) 
			for(col=0; col<4 && !flag; col++) if(tabel1[row][col]==cur) flag=true;
		--row, --col;

		row+='A', col+='A';
		cur = {(char)row, (char)col};
		cout << cur;
	}
}

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	// int t; cin >> t; while(t--)
	solve(), cout << endl;
}