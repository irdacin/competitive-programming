#include <bits/stdc++.h>
#define int long long
#define endl '\n'
#define exit(x) return void(cout << x)
#define len(x) (int) x.size()
using namespace std;

void solve(){
	// searching: meet-in-the-middle
	// https://www.geeksforgeeks.org/meet-in-the-middle/

	int p, n, k; 
	cin >> p >> n >> k;

	priority_queue<pair<int,string>, vector<pair<int,string>>, greater<pair<int,string>>> pq;
	while(p--){
		string province;
		cin.ignore();
		getline(cin, province);

		vector<int> nilai(n);
		for(auto &i:nilai) cin >> i;

		auto calc = [&](auto calc, int i, int sum, int end) -> vector<int>{
			if(i==end) return {sum};
			
			auto skip = calc(calc, i+1, sum, end);
			auto take = calc(calc, i+1, sum+nilai[i], end);

			vector<int> res;
			for(auto i:skip) res.push_back(i);
			for(auto i:take) res.push_back(i);
			return res;
		};

		vector<int> leftNilai = calc(calc, 0, 0, n/2);
		vector<int> rightNilai = calc(calc, n/2, 0, n);

		sort(rightNilai.begin(), rightNilai.end());

		// for(auto i:leftNilai) cout << i << ' '; cout << endl;
		// for(auto i:rightNilai) cout << i << ' '; cout << endl;

		int difMin = INT_MAX;
		for(auto i:leftNilai){
			if(k < i){
				difMin = min(difMin, i-k);
				continue;
			}

			int j = len(rightNilai)-1;
			for(int left=0, right=len(rightNilai)-1; left<=right;){
				int mid = (left+right)/2;
				if(i+rightNilai[mid] <= k) j = mid, left=mid+1;
				else right=mid-1;
			}
			// cout << "Index " << j << endl;
			
			if(i+rightNilai[j]!=0)
				difMin = min(difMin, abs(i+rightNilai[j] - k));
			if(j!=len(rightNilai)-1 && i+rightNilai[j+1]!=0) 
				difMin = min(difMin, abs(i+rightNilai[j+1] - k));
			if(j!=0 && i+rightNilai[j-1]!=0)
				difMin = min(difMin, abs(i+rightNilai[j-1] - k));
		}

		// cout << "Nilai Kota terdekat " << province << " => " << difMin << endl;
		// cout << endl;

		pq.push({difMin, province});
	}

	cout << pq.top().second;
}

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	// int t; cin >> t; while(t--)
	solve(), cout << endl;
}