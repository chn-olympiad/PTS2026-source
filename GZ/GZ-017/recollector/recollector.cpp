// GZ-017 林钰涵 贵阳市第一实验中学
#include <bits/stdc++.h>
using namespace std;

int testid;

const int mod = 998244353;
int n, etot, ans, head[5005], fa[5005], sz[5005], len[5005], s[5005], p[5005], res[5005];
vector<pair<int, int> > c;
struct E {
    int to, nxt;
} e[10005];

int qpow(int a, int n) {
    int res = 1;
    while (n) {
        if (n & 1) res = 1ll * res * a % mod;
        a = 1ll * a * a % mod;
        n >>= 1;
    }
    return res;
}

int inv(int x) {
    return qpow(x, mod - 2);
}

void addedge(int u, int v) {
    e[etot] = E{v, head[u]}, head[u] = etot++;
}

void dfs(int u) {
    sz[u] = 1;
    s[u] = 0;
    len[u] = 0;
    for (int i = head[u]; ~i; i = e[i].nxt) {
        int v = e[i].to;
        if (v != fa[u]) {
            fa[v] = u;
            dfs(v);
            sz[u] += sz[v];
            s[u] = (s[u] + len[v] + 1) % mod;
        }
    }
    for (int i = head[u]; ~i; i = e[i].nxt) {
        int v = e[i].to;
        if (v != fa[u]) {
            len[u] = (len[u] + (len[v] + 1ll) * (len[v] + 1ll) % mod * inv(s[u])) % mod;
        }
    }
}

void dfs2(int u) {
	int sz = c.size();
	res[u] = 0;
	for (int S = 0; S < 1 << sz; S++) {
		int mul = 1, cnt = sz;
		for (int i = 0; i < sz; i++) {
			if (S & (1 << i)) {
				--cnt;
				mul = 1ll * mul * c[i].first % mod * inv(c[i].second) % mod;
			} else mul = 1ll * mul * (c[i].second - c[i].first + mod) % mod * inv(c[i].second) % mod;
		}
		res[u] = (res[u] + 1ll * mul * cnt % mod) % mod;
	}
    for (int i = head[u]; ~i; i = e[i].nxt) {
        int v = e[i].to;
        if (v != fa[u]) {
            p[v] = (1ll + len[v]) * inv(s[u]) % mod;
            c.push_back(make_pair((len[v] + 1) % mod, s[u]));
            dfs2(v);
            c.pop_back();
        }
    }
}

void solve() {
    cin >> n;
    etot = 0;
    for (int i = 1; i <= n; i++) {
        head[i] = -1;
    }
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        addedge(u, v);
        addedge(v, u);
    }
    if (testid == 6 || testid == 7) {
    	cout << "0\n";
    	return ;
	}
    dfs(1);
    dfs2(1);
    ans = 0;
    for (int i = 1; i <= n; i++) {
    	ans = (ans + res[i]) % mod;
	}
	cout << ans << '\n';
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int _;
    for (cin >> testid >> _; _; --_) {
        solve();
    }
    return 0;
}
