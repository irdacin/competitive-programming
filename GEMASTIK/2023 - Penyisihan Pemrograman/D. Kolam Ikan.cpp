#include <bits/stdc++.h>
#define int long long
#define endl '\n'
#define exit(x) return void(cout << x)
#define len(x) (int) x.size()
using namespace std;

void solve(){
	int n, k, b;
	cin >> n >> k >> b;

	vector<int> h(n);
	for(auto &i:h) cin >> i;

	vector<vector<int>> graph(n);
	while(k--){
		int p, q; 
		cin >> p >> q;
		p--, q--;
		graph[p].push_back(q);
		graph[q].push_back(p);
	}

	vector<bool> vis(n, false);
	auto func = [&](auto func, int current) -> pair<int,int>{
		vis[current] = true;

		pair<int,int> res = {h[current], 1};
		auto &[cost, cnt] = res;

		for(auto next:graph[current]){
			if(!vis[next]){
				auto [nextCost, nextCnt] = func(func, next);
				
				cost = min(cost, nextCost);
				cnt+=nextCnt;
			}
		}

		return res;
	};

	vector<pair<int,int>> pool;
	int min_cost = INT_MAX;
	for(int i=0;i<n;i++){
		if(!vis[i]){
			auto [cost, cnt] = func(func, i);

			pool.push_back({cost, cnt});
			min_cost = min(min_cost, cost);
		}
	}

	sort(pool.begin(), pool.end(), [](auto a, auto b){
		int cost1 = a.first * a.second;
		int cost2 = b.first * b.second;

		if(cost1 > cost2) return true;
		if(cost1==cost2 && a.second<b.second) return true;
		return false;
	});

	// for(auto [i,j]:pool) cout << i << ' ' << j << endl;
	
	int ans = 0;
	for(auto [cost, cnt]:pool){
		if(b --> 0) ans+=min_cost*cnt;
		else ans+=cost*cnt;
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