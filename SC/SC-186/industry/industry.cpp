#include<bits/stdc++.h>
using namespace std;
template<typename T> inline void read(T &x){
	T s = 0; int st = 1; char c = getchar();
	while(c < '0' || c > '9') (c == '-') && (st = -1), c = getchar();
	while(c >= '0' && c <= '9') s = (s << 3) + (s << 1) + (c ^ 48), c = getchar();
	x = s * st; 
}
template<typename T, typename ...Args> inline void read(T &x, Args &...args){
	read(x); read(args...);
}
template<typename T> inline void write(T x){
	if(x < 0) putchar('-'), x = -x;
	if(x > 9) write(x / 10);
	putchar(x % 10 + 48);
}
const int N = 1e5 + 5;
int n;
vector<int> e[N];
inline void init(){
	read(n);
	for(int i = 1; i < n; ++i){
		int u, v;
		read(u, v);
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
}
inline bool calcA(int rt, int x, int y, int r){
	if(rt == x){
		if(y == x) return (1 <= r);
		else return (2 <= r);
	}
	else{
		if(y == rt) return (1 <= r);
		else if(y == x) return (2 <= r);
		else return (3 <= r);
	}
}
inline void runA(){
	int x;
	for(int i = 1; i <= n; ++i){
		if(e[i].size() > 1){
			x = i;
			break;
		}
	}
	int q;
	read(q);
	while(q--){
		int s, t, ox, oy, r, Ans = 0;
		read(s, t, ox, oy, r);
		if(ox == 0){
			if(oy == 0){
				Ans = calcA(s, x, t, r);
			}
			else{
				if(s == t) Ans = calcA(s, x, s, r);
				else if(s == x) Ans = calcA(s, x, x, r) + calcA(s, x, t, r);
				else if(t == x) Ans = calcA(s, x, x, r) + calcA(s, x, s, r);
				else Ans = calcA(s, x, s, r) + calcA(s, x, t, r) + calcA(s, x, x, r);
			}
		}
		else{
			int rt[3] = {-1, -1, -1};
			if(s == t) rt[0] = s;
			else if(s == x) rt[0] = x, rt[1] = t;
			else if(t == x) rt[0] = x, rt[1] = s;
			else rt[0] = s, rt[1] = x, rt[2] = t;
			for(int i = 0; i < 3; ++i){
				if(rt[i] == -1) continue;
				if(oy == 0) Ans += calcA(rt[i], x, t, r);
				else{
					if(s == t) Ans += calcA(rt[i], x, s, r);
					else if(s == x) Ans += calcA(rt[i], x, x, r) + calcA(rt[i], x, t, r);
					else if(t == x) Ans += calcA(rt[i], x, x, r) + calcA(rt[i], x, s, r);
					else Ans += calcA(rt[i], x, s, r) + calcA(rt[i], x, t, r) + calcA(rt[i], x, x, r);
				}
			}
		}
		write(Ans);
		putchar('\n');
	}
}

const int Nv = 2e3 + 5;
int f[Nv][Nv], sz[Nv], srt[Nv];
void dfs(int u, int fa){
	sz[u] = 1;
	for(int v : e[u]){
		if(v == fa) continue;
		dfs(v, u);
		sz[u] += sz[v];
	}
}
inline void runv(){
	for(int i = 1; i <= n; ++i){
		for(int j = 1; j <= n; ++j) sz[j] = 0, srt[j] = j;
		dfs(i, 0);
		sort(srt + 1, srt + 1 + n, [](int k1, int k2){
			return sz[k1] > sz[k2];
		});
		int rnk = 0;
		for(int j = 1; j <= n; ++j){
			if(j == 1 || sz[srt[j]] < sz[srt[j - 1]]) rnk = j;
			f[i][srt[j]] = rnk;
		}
	}
	int q; read(q);
	while(q--){
		int s, t, ox, oy, r, Ans = 0;
		read(s, t, ox, oy, r);
		Ans = (f[s][t] <= r);
		write(Ans);
		putchar('\n');
	}
}
int dep[N], fv[20][N];
void sfd(int u, int fa){
	dep[u] = dep[fa] + 1;
	fv[0][u] = fa;
	for(int i = 1; i <= 19; ++i) fv[i][u] = fv[i - 1][fv[i - 1][u]];
	for(int v : e[u]){
		if(v == fa) continue;
		sfd(v, u);
	}
}
inline int Lca(int u, int v){
	if(dep[u] < dep[v]) swap(u, v);
	for(int i = 19; i >= 0; --i){
		if(dep[fv[i][u]] >= dep[v]) u = fv[i][u];
	}
	if(u == v) return u;
	for(int i = 19; i >= 0; --i){
		if(fv[i][u] != fv[i][v]){
			u = fv[i][u];
			v = fv[i][v];
		}
	}
	return fv[0][u];
}
inline int getsum(int s, int t){
	if(s == t) return 1;
	return dep[s] + dep[t] - 2 * dep[Lca(s, t)] + 1; 
}
inline void run(){
	sfd(1, 0);
	int q; read(q);
	while(q--){
		int s, t, ox, oy, r, Ans = 0, s2, t2;
		read(s, t, ox, oy, r);
		if(ox == 0) s2 = s;
		else s2 = t;
		if(oy == 0) t2 = t;
		else t2 = s;
		write(1ll * getsum(s, s2) * getsum(t2, t));
		putchar('\n');
	}
}
int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
//	freopen("industry12.in", "r", stdin);
//	freopen("mine.ans", "w", stdout);
	int c;
	read(c);
	init();
	if(c == 1) runA();
	else if(c >= 5 && c <= 8) runv();
	else run();
	return 0;
}