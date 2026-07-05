#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

inline int read() {
	int x=0;char ch=getchar();
	while(!isdigit(ch))ch=getchar();
	while(isdigit(ch))x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
	return x;
}

int DGT[110];

inline void wrt(ll x) {
	int LEN = 0;
	DGT[1] = 0;
	while (x) {
		DGT[++LEN] = x % 10;
		x /= 10;
	}
	LEN = max(LEN, 1);
	for (int i = LEN; i >= 1; i--) {
		putchar(DGT[i] + '0');
	}
	return;
}

const ll mod = 998244353;

struct node {
	int to;
	int nxt;
} e[100100];

int id, T, n, tot;
int head[5100];
int sz[5100];
int son[5100];
ll SUM;
ll dep[5100];
ll dp[5100][5100];
ll q[5100];
ll tmp[5100];
ll p[5100];
ll ans[5100];
ll inv[100100];
ll mn[5100];

inline void add(int u, int v) {
	tot++;
	e[tot].to = v;
	e[tot].nxt = head[u];
	head[u] = tot;
	return;
}

inline ll ksm(ll x, ll y) {
	ll ss = 1;
	while (y) {
		if (y & 1) {
			ss = ss * x % mod;
		}
		x = x * x % mod;
		y >>= 1;
	}
	return ss;
}

inline ll inc(ll x, ll y) {
	return (x + y >= mod ? x + y - mod : x + y);
}

void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1;
	son[u] = 0;
	dp[u][0] = 1;
	for (int i = head[u]; i; i = e[i].nxt) {
		int v = e[i].to;
		if (v == fa) {
			continue;
		}
		dfs(v, u);
		for (int j = 1; j <= sz[v]; j++) {
			for (int k = 0; k <= sz[u]; k++) {
				tmp[j + k] = (tmp[j + k] + dp[v][j] * dp[u][k]) % mod;
			}
		}
		sz[u] += sz[v];
		for (int j = 0; j <= sz[u]; j++) {
			dp[u][j] = tmp[j];
			tmp[j] = 0;
		}
		if (sz[v] > sz[son[u]]) {
			son[u] = v;
		}
	}
	if (son[u]) {
		for (int i = 0; i <= sz[u]; i++) {
			q[i] = dp[u][i];
			dp[u][i] = 0;
		}
		for (int i = head[u]; i; i = e[i].nxt) {
			int v = e[i].to;
			if (v == fa) {
				continue;
			}
			for (int k = 0; k <= sz[u]; k++) {
				tmp[k] = q[k];
				p[k] = 0;
			}
			ll xx = ksm(dp[v][mn[v]], mod - 2);
			for (int j = 0; j <= sz[u] - sz[v]; j++) {
				p[j] = tmp[j + mn[v]] * xx % mod;
				for (int k = 1; k <= sz[v]; k++) {
					tmp[j + k] = (tmp[j + k] - p[j] * dp[v][k]) % mod;
				}
			}
			for (int j = 0; j <= sz[u] - sz[v]; j++) {
				if (p[j] < 0) {
					p[j] += mod;
				}
				for (int k = 1; k <= sz[v]; k++) {
					ll yy = p[j] * dp[v][k] % mod * k % mod * inv[j + k] % mod;
					ans[v] = inc(ans[v], yy);
					dp[u][k] = inc(dp[u][k], yy);
				}
			}
		}
	}
	sz[u]++;
	for (int i = sz[u]; i >= 1; i--) {
		dp[u][i] = dp[u][i - 1];
		dp[u][i - 1] = 0;
	}
	mn[u] = 1;
	for (int i = 1; i <= sz[u]; i++) {
		if (dp[u][i]) {
			mn[u] = i;
			break;
		}
	}
	//~ if (u == 1) {
		//~ cout << "!!" << dp[u][1] << " " << son[u] << endl;
		//~ cout << ans[2] << " " << ans[3] << endl;
		//~ cout << "@@" << ans[3] * 3 % mod << endl;
		//~ cout << "@@" << ans[2] * 3 % mod << endl;
	//~ }
	return;
}

void dfs2(int u, int fa) {
	for (int i = head[u]; i; i = e[i].nxt) {
		int v = e[i].to;
		if (v == fa) {
			continue;
		}
		ans[v] = (ans[u] + ans[v]) % mod;
		dfs2(v, u);
	}
	return;
}

int main() {
	//~ freopen("recollector7.in", "r", stdin);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	inv[0] = inv[1] = 1;
	for (int i = 2; i <= 100000; i++) {
		inv[i] = inv[mod % i] * (mod - mod / i) % mod;
	}
	dep[0] = -1;
	id = read();
	T = read();
	while (T--) {
		n = read();
		for (int i = 1; i < n; i++) {
			int u, v;
			u = read();
			v = read();
			add(u, v);
			add(v, u);
		}
		dfs(1, 0);
		dfs2(1, 0);
		SUM = 0;
		for (int i = 1; i <= n; i++) {
			ans[i] = (dep[i] - ans[i] + mod) % mod;
			SUM = (SUM + ans[i]) % mod;
			//~ wrt(ans[i]);
			//~ putchar(' ');
		}
		SUM = (SUM % mod + mod) % mod;
		//~ putchar('\n');
		wrt(SUM);
		putchar('\n');
		tot = 0;
		for (int i = 1; i <= n; i++) {
			for (int j = 0; j <= sz[i]; j++) {
				dp[i][j] = 0;
			}
			head[i] = 0;
			ans[i] = 0;
			sz[i] = 0;
		}
	}
	return 0;
}
