#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
#define fi first
#define se second
#define pb push_back
#define mkp make_pair

int subid, T;
void init(int c, int t) {
	subid = c, T = t;
}

void report(int c);
void invert(vector<int> s);	

const int N = 505;
int n, m, k, p;
int mtr[N][N];

bool flg;
bool vis[N];
void dfs(int x, int cnt, int now) {
	if (flg)
		return ;
	if (cnt == k) {
		if (now > 0) 
			flg = true;
		return ;
	}
	if (x == n + 1)
		return ;
	int res = 0;
	for (int i = 1; i < x; i++)
		if (vis[i])
			res += mtr[x][i] ? -1 : 1;
	vis[x] = 1;
	dfs(x + 1, cnt + 1, now + res);
	if (flg)
		return ;
	vis[x] = 0;
	dfs(x + 1, cnt, now);
}
vector<int> fnd() { //找到一个有贡献的点集 
	flg = 0;
	memset(vis, 0, sizeof vis);
	dfs(1, 0, 0);
	vector<int> res;
	if (flg) {
		for (int i = 1; i <= n; i++)
			if (vis[i])
				res.pb(i);
	}
	else
		for (int i = 1; i <= k; i++)
			res.pb(-1);
	return res;
}

void mdf(vector<int> s) {
	for (int i = 0; i < k; i++)
		for (int j = 0; j < k; j++) if (i != j) {
			mtr[s[i]][s[j]] = !mtr[s[i]][s[j]];
		}
}
vector<vector<int>> ans;

void output_mtr() {
	for (int i = 1; i <= n; i++, cout << '\n')
		for (int j = 1; j <= n; j++)
			cout << mtr[i][j] << ' ';
}
int getans() {
	int cnt = 0;
	for (int i = 1; i <= n; i++)
		for (int j = i + 1; j <= n; j++)
			cnt += mtr[i][j];
	return cnt;
}

void starmap(int _n, int _m, int _k, int _p, vector<int> _u, vector<int> _v) { 
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= n; j++)
			mtr[i][j] = 0;
	n = _n, m = _m, k = _k, p = _p;
	for (int i = 0; i < m; i++) {
		mtr[_u[i]][_v[i]] = mtr[_v[i]][_u[i]] = 1;
	}
	
	ans.clear();
	int tmp = 0;
	while (true) {
		auto s = fnd();
		if (s[0] == -1)
			break;
		if (ans.size() == _p)
			break;
		mdf(s);
		ans.pb(s);
	}
	
	report(getans());
	for (auto i: ans) {
		invert(i);
	}
}
