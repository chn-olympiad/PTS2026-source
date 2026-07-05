#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5+5, MAXLOG = 21;

int c, n, m, u, v;
int fa[MAXN][MAXLOG], dep[MAXN], siz[MAXN], id[MAXN], t[MAXN], rk[MAXN];
vector<int> G[MAXN], S, T, sub[MAXN];

struct Q{
	int s,t, ox, oy, r;
} q[MAXN];

void dfs(int node, int father){
	dep[node] = dep[father]+1; fa[node][0] = father;
	for (int i=1; i<MAXLOG; i++) fa[node][i] = fa[fa[node][i-1]][i-1];
	for (int i=0; i<G[node].size(); i++){
		int u = node, v = G[node][i];
		if (v == father) continue; dfs(v, u);
	}
}

int LCA(int u, int v){
	if (dep[u] > dep[v]) swap(u, v);
	int tmp = dep[v]-dep[u];
	for (int i=0; tmp!=0; i++, tmp>>=1){
		if (tmp&1) v = fa[v][i];
	} if (u == v) return v;
	for (int i=MAXLOG-1; i>=0; i--){
		if (fa[u][i] != fa[v][i]) u = fa[u][i], v = fa[v][i];
	} return fa[v][0];
}

void dfs2(int node, int fa){
	siz[node] = 1;
	for (int i=0; i<G[node].size(); i++){
		int u = node, v = G[node][i];
		if (v == fa) continue;
		dfs2(v, u); siz[u] += siz[v];
		for (int j=0; j<sub[v].size(); j++) sub[u].push_back(sub[v][j]);
		sub[u].push_back(v);
	}
}

bool cmp(int a, int b){
	return siz[a] < siz[b];
}

bool cmp2(int a, int b){
	int sza = sub[a].size(), szb = sub[b].size();
	for (int i=0; i<min(sza, szb); i++){
		int u = sub[a][i], v = sub[b][i];
		if (rk[u] != rk[v]) return rk[u] < rk[v];
	}
	return sza > szb;
}

bool cmp3(int a, int b){
	return rk[a] < rk[b];
}

bool equ(int a, int b){
	return ((!cmp2(a, b)) && (!cmp2(b, a)));
}

bool equ2(int a, int b){
	return ((!cmp3(a, b)) && (!cmp3(b, a)));
}

int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d%d", &c, &n);
	for (int i=1; i<n; i++){
		scanf("%d%d", &u, &v);
		G[u].push_back(v);
		G[v].push_back(u);
	}
	scanf("%d", &m);
	for (int i=1; i<=m; i++) scanf("%d%d%d%d%d", &q[i].s, &q[i].t, &q[i].ox, &q[i].oy, &q[i].r);
	if (c == 1){
		int u = 0;
		for (int i=1; i<=n; i++) if (G[i].size() >= 2) u = i;
		for (int i=1; i<=m; i++){
			int s = q[i].s, t = q[i].t, ox = q[i].ox, oy = q[i].oy, r = q[i].r;
			S.clear(), T.clear();
			if (ox == 0) S.push_back(s);
			else{
				int fs = (s == u), ft = (t == u);
				if (fs == 0 && ft == 0) S.push_back(s), S.push_back(u), S.push_back(t);
				else if (fs == 1 && ft == 1) S.push_back(u);
				else if (fs == 1) S.push_back(u), S.push_back(t);
				else S.push_back(u), S.push_back(s);
			}
			if (oy == 0) T.push_back(t);
			else{
				int fs = (s == u), ft = (t == u);
				if (fs == 0 && ft == 0) T.push_back(s), T.push_back(u), T.push_back(t);
				else if (fs == 1 && ft == 1) T.push_back(u);
				else if (fs == 1) T.push_back(u), T.push_back(t);
				else T.push_back(u), T.push_back(s);
			}
			int ans = 0;
			for (int j=0; j<S.size(); j++){
				for (int k=0; k<T.size(); k++){
					int v = S[j], w = T[k], rk = 0;
					if (v == u) rk = (w == u ? 1 : 2);
					else rk = (w == v ? 1 : (w == u ? 2 : 3));
					ans += (rk <= r);
				}
			}
			printf("%d\n", ans);
		}
		return 0;
	}
	if (c == 2){
		dfs(1, 1);
		for (int i=1; i<=m; i++){
			int s = q[i].s, t = q[i].t, ox = q[i].ox, oy = q[i].oy, r = q[i].r;
			if (ox == 0 && oy == 0){ printf("%d\n", (s == t)); continue; }
			if (ox == 0 || oy == 0){ printf("1\n"); continue; }
			int lca = LCA(s, t);
			printf("%d\n", dep[s]+dep[t]-dep[lca]*2+1);
		}
		return 0;
	}
	if (c <= 11){
		for (int i=1; i<=m; i++){
			int s = q[i].s, T = q[i].t, R = q[i].r;
			for (int j=1; j<=n; j++) sub[j].clear(), id[j] = j, rk[j] = 0; rk[0] = -1;
			dfs2(s, s);
			sort(id+1, id+n+1, cmp);
			int l = 1, r = 1;
			while (true){
				while (r+1 <= n && siz[id[r+1]] == siz[id[l]]) r++;	
				int cnt = 0, rnk = 0;
				for (int j=l; j<=r; j++) cnt++, t[cnt] = id[j];
				for (int j=1; j<=cnt; j++) sort(sub[t[j]].begin(), sub[t[j]].end(), cmp3);
				for (int j=1; j<l; j++) cnt++, t[cnt] = id[j];
				sort(t+1, t+cnt+1, cmp2);
				rk[t[1]] = 0;
				for (int j=2; j<=cnt; j++){
					if (equ(t[j-1], t[j])) rk[t[j]] = rnk;
					else rnk++, rk[t[j]] = rnk;
				}
				l = r+1; r = r+1;
				if (l > n) break;  
			}
			sort(id+1, id+n+1, cmp3);
			//for (int j=1; j<=n; j++) cout << id[j] << " "; cout << "\n";
			int rnk = 0;
			for (int j=1; j<=n; j++){
				if (!equ2(id[j], id[j-1])) rnk++;
				if (id[j] == T) break;
			}
			//printf("rnk = %d\n", rnk);
			printf("%d\n", (rnk <= R));
		}
		//cerr << clock()*1.0/CLOCKS_PER_SEC << "\n";
		return 0;
	}
	return 0;
}