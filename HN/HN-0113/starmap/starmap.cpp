#include<bits/stdc++.h>
#include "starmap.h"

// #define DEBUG_OUTPUT

using namespace std;
using ll = long long;

const int MAXN = 5e2 + 15, MAXP = 2e5 + 25;

int test_number;

bool vis[MAXN][MAXN];

void init(int c, int t) {
	test_number = c;
}

int mxans;
vector<vector<int> >d;

void dfs(int i, int cnt, const int k, const int p, const int n, int ans, vector<vector<int> >nd) {
	if(cnt == k + 1) {
		i++, cnt = 1;
		for(int s = 0; s < k; s++) {
			for(int j = s + 1; j < k; j++) {
				ans -= vis[nd.back()[s]][nd.back()[j]];
				vis[nd.back()[s]][nd.back()[j]] ^= 1;
				ans += vis[nd.back()[s]][nd.back()[j]];
				ans -= vis[nd.back()[j]][nd.back()[s]];
				vis[nd.back()[j]][nd.back()[s]] ^= 1;
				ans += vis[nd.back()[j]][nd.back()[s]];
			}
		}
		if(ans > mxans){
			d = nd;
			mxans = ans;
		}
		if(i > min(4, p)) {
			// for(auto s : nd) {
			// 	for(int b : s)cout << b << ' ';cout << '\n';
			// }
			// cout << ans << '\n';
			return;
		}
		nd.push_back({});
	}
	for(int s = (nd.back().size() ? nd.back().back() + 1 : 1); s <= n; s++) {
		auto tmp = nd;
		tmp.back().push_back(s);
		dfs(i, cnt + 1, k, p, n, ans, tmp);
	}
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	mxans = 0;
	int cnt = 0;
	for(int i = 0; i < m; i++) {
		vis[u[i]][v[i]] = vis[v[i]][u[i]] = 1;
		cnt += 2;
	}
	dfs(1, 1, k, p, n, cnt, {{}});
	report(mxans / 2);
	for(auto s : d)invert(s);
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= n; j++) {
			vis[u[i]][v[i]] = vis[v[i]][u[i]] = 0;
		}
	}
}