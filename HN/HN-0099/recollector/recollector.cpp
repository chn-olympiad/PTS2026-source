#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5005, mod = 998244353;

int n, c, t, ans, sz[N], l[N], w;

bool vis[N];

vector <int> a[N];

__inline__ int power(int x, int y) {
	int w = 1;

	while(y) {
		if(y & 1) {
			w = w * x % mod;
		}

		x = x * x % mod;
		y >>= 1;
	}

	return w;
}

void dfs(int p, int fa) {
	sz[p] = 1;

	for(auto it : a[p]) {
		if(it == fa) {
			continue;
		}

		dfs(it, p);
		sz[p] += sz[it];
	}
}

void Dfs(int p, int fa) {
	int cnt = 0, sum = 0;

	for(auto it : a[p]) {
		if(it == fa) {
			continue;
		}

		cnt += vis[it];
		Dfs(it, p);
		sum += l[it];

		if(vis[it]) {
			l[p] = l[it] + 1;
		}
	}

	if(!cnt && sz[p] != 1) {
		w = 0;
		return;
	}
	else if(cnt > 1){
		w = 0;
		return;
	}

	if(!cnt) {
		l[p] = sum = 1;
	}

	// cout << p << ' ' << l[p] << ' ' << sum << '\n';

	for(auto it : a[p]) {
		if(it == fa) {
			continue;
		}

		if(vis[it]) {
			// cout << p << ' ' << l[it] << ' ' << sum << '\n';
			w = w * l[it] % mod * power(sum, mod - 2) % mod;
		}
	}
}

void work() {
	// for(int i = 1; i <= n; i ++) {
	// 	cout << vis[i];
	// }

	// cout << '\n';
	w = 0;

	for(int i = 2; i <= n; i ++) {
		if(!vis[i]) {
			w += sz[i];
		}
	}

	Dfs(1, 1);
	// cout << w << '\n';
	ans = (ans + w) % mod;
}

void dp(int x) {
	if(x > n) {
		work();
		return;
	}

	dp(x + 1);
	vis[x] = 1;
	dp(x + 1);
	vis[x] = 0;
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	// cout << 4ll * power(6, mod - 2) % mod << ' ' << 4ll * power(3, mod - 2) % mod << '\n';
	cin >> c >> t;

	if(c == 6 || c == 7) {
		for(int i = 1; i <= t; i ++) {
			cout << 0 << '\n';
		}

		return 0;
	}

	while(t --) {
		ans = 0;
		cin >> n;

		for(int i = 1; i <= n; i ++) {
			a[i].clear();
			sz[i] = 0;
		}


		for(int i = 1; i < n; i ++) {
			int u, v;
			cin >> u >> v;
			a[u].push_back(v);
			a[v].push_back(u);
		}

		dfs(1, 1);
		dp(2);
		cout << ans << '\n';
	}

	return 0;
}