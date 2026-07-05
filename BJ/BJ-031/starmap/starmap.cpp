#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int MAXN = 505, MAXL = 2e5+5;

int C, T, K, N, f, tot;
int tmp[MAXN];
int d[MAXN][MAXN];
set<int> st[MAXN];
vector<int> opr[MAXN];

struct Op{
	int r, s, t;
} op[MAXL];

void init(int c, int t){ C = c; T = t; return; }

void chk(){
	if (f == 1) return;
	int c1 = 0, c2 = 0;
	for (int i=1; i<K; i++){
		for (int j=i+1; j<=K; j++){
			int u = tmp[i], v = tmp[j];
			c1 += (d[u][v] == 0);
			c2 += (d[u][v] == 1);
		}
	}
	if (c1 <= c2) return; f = 1;
	for (int i=1; i<K; i++){
		for (int j=i+1; j<=K; j++){
			int u = tmp[i], v = tmp[j];
			d[u][v] ^= 1;
			d[v][u] ^= 1;
		}
	}
	tot++;
	opr[tot].clear();
	for (int i=1; i<=K; i++) opr[tot].push_back(tmp[i]);
}

void dfs(int step, int lst){
	if (f == 1) return;
	if (step == K+1){ chk(); return; }
	if (K-step+1 > N-lst) return;
	for (int i=lst+1; i<=N; i++) tmp[step] = i, dfs(step+1, i);
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
	K = k; N = n;
	if (C <= 4){
		tot = 0;
		for (int i=1; i<=n; i++) for (int j=1; j<=n; j++) d[i][j] = 0;
		for (int i=0; i<m; i++){
			int s = u[i], t = v[i];
			d[s][t] = d[t][s] = 1;
		}
		for (int i=1; i<=p; i++){
			f = 0; dfs(1, 0);
			if (f == 0) break;
		}
		int ans = 0;
		for (int i=1; i<=n; i++) for (int j=i+1; j<=n; j++) ans += d[i][j];
		report(ans);
		for (int i=1; i<=tot; i++) invert(opr[i]);
		return;
	}
	int tot = 0, ans = 0;
	for (int i=1; i<=n; i++) st[i].clear();
	for (int i=1; i<=n; i++){
		for (int j=1; j<=n; j++){
			if (i == j) continue;
			st[i].insert(j);
		}
	}
	for (int i=0; i<m; i++){
		int s = u[i], t = v[i];
		st[s].erase(t);
		st[t].erase(s);
	}
	for (int i=1; i<=p; i++){
		int r = 0;
		for (int j=1; j<=n; j++){
			if (st[j].size() < 2) continue;
			r = j; break;
		}
		if (r == 0) break;
		int s = (*st[r].begin()), t = (*++st[r].begin());
		tot++; op[tot] = {r, s, t};
		st[r].erase(s);
		st[s].erase(r);
		st[r].erase(t);
		st[t].erase(r);
		if (st[s].count(t)) st[s].erase(t), st[t].erase(s);
		else st[s].insert(t), st[t].insert(s);
	}
	for (int i=1; i<=n; i++){
		int s = st[i].size();
		ans += (n-1)-s;
	}
	ans >>= 1;
	report(ans);
	vector<int> a;
	for (int i=1; i<=tot; i++){
		int r = op[i].r, s = op[i].s, t = op[i].t;
		a.clear();
		a.push_back(r), a.push_back(s), a.push_back(t);
		invert(a);
	}
}