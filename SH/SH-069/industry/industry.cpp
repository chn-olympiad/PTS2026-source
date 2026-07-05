#include "perm.h"
#include <bits/stdc++.h>
#define N1 110
#define N 100010
namespace SOLVEBF {
	int Q[N1][N1];
	bool vis[N1];
	std :: vector <int> ans;
}
namespace SOLVE {
	int L[N], R[N], nxt[N], pre[N];
	bool vis[N];
	std :: vector <int> ans;
}
struct node {
	int id, val;
	bool operator < (const node &p) const {
		return val < p.val;
	}
};
bool cmp (node a, node b) {
	return a.val < b.val;
}
// TeamA$2026SX_Day2*AC~
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
void init(int c, int t) {
	return;
}
std :: vector <int> solveBF(int n) {
	using namespace SOLVEBF;
	for (int i = 0; i < n; ++i) vis[i] = false;
	ans.clear();
	memset(Q, 1, sizeof(Q));
	for (int i = 0; i < n; ++i)
		for (int j = i + 1; j < n; ++j) {
			Q[i][j] = query(i, j);
			//std :: cout << i << " " << j << " " << Q[i][j] << "\n";
		}
	for (int i = 1; i <= n; ++i)
		ans.push_back(-1);
	for (int i = 0; i < n; ++i)
		for (int j = i; j < n; ++j)
			if (Q[i][j] < Q[i][j + 1])
				ans[j + 1] = Q[i][j], vis[Q[i][j]] = true;
	for (int i = 1; i < n; ++i)
		for (int j = i; j < n; ++j)
			if (Q[i][j] < Q[i - 1][j])
				ans[i - 1] = Q[i][j], vis[Q[i][j]] = true;
	int now = 0;
	for (int i = 0; i < n; ++i)
		if (ans[i] < 0) ans[i] = -now - 1;
		else now = ans[i];
	now = 0;
	for (int i = n - 1; i >= 0; --i)
		if (ans[i] < 0) ans[i] = std :: min(ans[i], -now - 1);
		else now = ans[i];
	for (int i = 0; i < n; ++i) {
		if (ans[i] >= 0) continue;
		now = -ans[i] - 1;
		while (vis[now]) ++now;
		ans[i] = now; vis[now] = true;
	}
	//for (int i = 0; i < n; ++i)
		//std :: cout << ans[i] << " ";
	return ans;
}
std :: vector <int> solve(int n) {
	double st = clock();
	using namespace SOLVE;
	for (int i = 0; i < n; ++i) vis[i] = false;
	ans.clear();
	for (int i = 0; i <= n + 1; ++i)
		L[i] = R[i] = (1 << 20);	
	for (int i = 1; i <= n; ++i)
		ans.push_back(-1);
	//return ans;
	int loc = 0;
	for (int i = n - 1; i >= 0; --i) {
		L[i] = query(0, i);
		if (L[i] == 0) {
			loc = i + 1;
			break;
		}
	}
	ans[loc] = 0; vis[0] = true;
	for (int j = loc; j < n; ++j)
		if (L[j] < L[j + 1]) 
			ans[j + 1] = L[j], vis[L[j]] = true;
	for (int i = loc - 1; i >= 1; --i) R[i] = query(i, n - 1);
	if (loc > 0) R[loc] = R[loc - 1];
	R[0] = n;
	for (int i = 1; i <= loc; ++i) {
		if (R[i] < R[i - 1])
		ans[i - 1] = R[i], vis[R[i]] = true;
	}
	//return ans;

	int now = 0;
	for (int i = 0; i < n; ++i)
		if (ans[i] < 0) ans[i] = -now - 1;
		else now = ans[i];
	now = 0;
	for (int i = n - 1; i >= 0; --i)
		if (ans[i] < 0) ans[i] = std :: min(ans[i], -now - 1);
		else now = ans[i];
	//return ans;

	//double st = clock();

	std :: vector <node> es;
	for (int i = 0; i < n; ++i)
		if (ans[i] < 0) es.push_back((node{i, -ans[i] - 1}));
	sort(es.begin(), es.end());
	now = 0;
	for (int i = 0; i < es.size(); ++i) {
		while(vis[now]) ++now;
		ans[es[i].id] = now; ++now;
	}

	//std :: cout << clock() - st << " ";
	
	//std :: cout << cnt << "\n";
	//for (int i = 0; i < n; ++i)
		//std :: cout << ans[i] << " ";
	return ans;
}
std :: vector <int> perm(int n) {
	if (n <= 100)
		return solveBF(n);
	else
		return solve(n);
}


