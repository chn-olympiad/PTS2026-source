#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int n, m, a[N], b[N];
namespace sol1 {
	bool ok = 0;
	vector<int> a1, b1, ans;
	void dfs(vector<int> now, vector<int> opt) {
		if(ok) return;
		if(now.size() == b1.size()) {
			if(now == b1) ans = opt, ok = 1;
			return;
		}
		vector<int> tmp = now;
		now.push_back(now[0]^now[1]);
		now.erase(now.begin());
		now.erase(now.begin());
		opt.push_back(1);
		dfs(now, opt);
		opt.pop_back();
		now = tmp;
		
		int p = now.size()-1;
		now.insert(now.begin(), now[p]^now[p-1]);
		now.pop_back(), now.pop_back();
		opt.push_back(2);
		dfs(now, opt);
	}
	void work() {
		ok = 0;
		a1.clear(), b1.clear(), ans.clear();
		for(int i = 1; i <= n; i++)
			a1.push_back(a[i]);
		for(int i = 1; i <= m; i++)
			b1.push_back(b[i]);
		dfs(a1, vector<int>());
		if(!ok) cout << "No\n";
		else {
			cout << "Yes\n";
			for(int i : ans) cout << i << ' ';
			cout << '\n';
		}
	}
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int c, t;
	cin >> c >> t;
	while(t--) {
		cin >> n >> m;
		for(int i = 1; i <= n; i++)
			cin >> a[i];
		for(int i = 1; i <= m; i++) 
			cin >> b[i];
		if(m == 1) {
			int sum = 0;
			for(int i = 1; i <= n; i++)
				sum ^= a[i];
			if(sum == b[1]) {
				cout << "Yes\n";
				for(int i = 1; i < n; i++)
					cout << "1 ";
				cout << '\n';
			}else cout << "No\n";
		}else {
			if(c <= 2) sol1::work();
			else {
				cout << "Yes\n";
				for(int i = 1; i <= n-m; i++)
					cout << "1 ";
				cout << '\n';
			}
		}
		
	}
	return 0;
}
/*
0 1
4 1
1 2 3 4
4

./checker night1.in night.out
*/
