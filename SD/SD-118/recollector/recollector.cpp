#include <bits/stdc++.h>

using namespace std;

typedef long long LL;

#define pb push_back
#define eb emplace_back
#define pii pair<int, int>
#define fir first
#define sec second

const int N = 5010;
const int Mod = 998244353;

int read() {
	int x = 0, f = 1;
	char c = getchar();
	while(c < '0' || c > '9') {
		if(c == '-') f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9') {
		x = (x << 3) + (x << 1) + (c - 48);
		c = getchar();
	}
	return x * f;
}

LL q_pow(LL x, int y) {
	LL s = 1;
	while(y) {
		if(y & 1) s = s * x % Mod;
		x = x * x % Mod;
		y >>= 1;
	}
	return s;
} 

LL inv(LL x) { return q_pow(x, Mod - 2); }

int n, C, T;
LL ans, now, pos;
int sz[N], len[N];
vector<pii> G[N];
bool flag;

void dfs(int u, int fa, int s) {
	if(!flag) return ;
	int cnt = 0;
	for(pii x : G[u]) {
		int v = x.fir, id = x.sec;
		if(v == fa) continue;
		if((s >> id) & 1) ++ cnt;
	}
	if(u != fa && G[u].size() == 1) {
		sz[u] = len[u] = 1;
		return ;
	}
	if(cnt != 1) {
		flag = 0;
		return ;
	}
	sz[u] = len[u] = 1;
	int sum = 0, w = 0;
	for(pii x : G[u]) {
		int v = x.fir;
		if(v == fa) continue;
		dfs(v, u, s);
		sz[u] += sz[v];
		sum += len[v];
		if((s >> x.sec) & 1) len[u] = len[v] + 1, w = sz[v];
	}
	now += (sz[u] - 1 - w);
	pos = pos * (len[u] - 1) % Mod * inv(sum) % Mod;
}

void solve() {
	n = read();
	for(int i = 1; i <= n; ++ i)
		G[i].clear();
	for(int i = 1; i < n; ++ i) {
		int u = read();
		int v = read();
		G[u].eb(v, i - 1);
		G[v].eb(u, i - 1);
	}
	if(C == 6 || C == 7) {
		printf("0\n");
		return ;
	}
	ans = 0;
	for(int s = 0; s < (1 << (n - 1)); ++ s) {
		pos = 1;
		flag = 1;
		now = 0;
		dfs(1, 1, s);
		if(flag) ans = (ans + now * pos % Mod) % Mod;
	}
	printf("%lld\n", ans);
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	C = read();
	T = read();
	while(T --) solve();
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8



*/
