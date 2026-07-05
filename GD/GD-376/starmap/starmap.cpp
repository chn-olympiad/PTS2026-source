#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define rep(i,j,k) for(int i=(j);i<=k;i++)
#define per(i,j,k) for(int i=(j);i>=k;i--)
inline int read();
const int N = 510;
bool g[N][N];
vector<vector<int>> ans, now;
int n, m, k, p, res, sum, len;
void init(int c, int t) {
	return;
}
vector<int> ad[N];
bool st[N][N];
void dfs(int l);
void rev(int l) {
	rep(i, 0, k - 1) {
		rep(j, i + 1, k - 1) {
			res += (g[ad[l][i]][ad[l][j]] ? -1 : 1);
			g[ad[l][i]][ad[l][j]] = !g[ad[l][i]][ad[l][j]];
		}
	}
}
void add(int l, int cnt) {
	if (cnt == k) {
		rev(l);
		now.push_back(ad[l]);
//		cout << "h";
//		bug(ad[l].size());
//		for (auto i : ad[l]) cout << i << ' ';
//		cout << endl;
		dfs(l + 1);
		now.pop_back();
		rev(l);
		return;
	}
	rep(i, 1, n) {
		if (st[l][i]) continue;
		st[l][i] = true;
		ad[l].push_back(i);
		add(l, cnt + 1);
		ad[l].pop_back();
		st[l][i] = false;
	}
	return;
}
void dfs(int l) {
	if (res > sum) {
		rep(i, 0, now.size() - 1) {
			if (i >= ans.size()) ans.push_back(now[i]);
			else {
				rep(j, 0, now[i].size() - 1) ans[i][j] = now[i][j];
			}
		}
		sum = res, len = l;
	}

	if (l >= p) return;
	add(l, 0);
	return;
}
void starmap(int nn, int mm, int kk, int pp, vector<int> u, vector<int> v) {
	n = nn, m = mm, k = kk, p = pp, res = sum = mm;
	rep(i, 0, m - 1) g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
	dfs(0);
//	ad.resize(k);
//	ad={1,3};
//	rev();
//	ad={1,4};
//	rev();
//	ad={2,4};
//	rev();
//	ad={3,4};
//	rev();
//	cout<<res<<endl;
//	cout << sum << endl;

	report(sum);
	for (auto i : ans) {
		invert(i);
	}
}
/*
0 1
4 2 2 4
1 2
2 3
*/
