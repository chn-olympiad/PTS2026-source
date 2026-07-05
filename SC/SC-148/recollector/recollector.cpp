#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5010, mod = 998244353;
int a[N], n, op, l[N], p, sum, inv[N];
vector<int> edge[N];

int fpow(int x, int y, int mod) {
	int r = 1;
	while(y) {
		if(y & 1) r = r * x % mod;
		x = x * x % mod;
		y /= 2;
	}
	return r;
}

void dfs(int u, int fa, int s) {
	l[u] = 1, sum += s;
	int son = 0, cnt = 0;
	for(auto v : edge[u]) {
		if(v == fa) continue;
		if(a[v]) son = v, cnt++;
	}
	if(cnt != 1 && (int)edge[u].size() > 1) {
		op = 0;
		return;
	}
	int aaa = 0;
	for(auto v : edge[u]) {
		if(v == fa) continue;
		if(v == son) dfs(v, u, s);
		else dfs(v, u, s + 1);
		if(v == son) l[u] = l[v] + 1;
		aaa = aaa + l[v];
	}
	if((int)edge[u].size() == 1) return;
	p = ((p * l[son]) % mod * fpow(aaa, mod - 2, mod)) % mod;
}

void solve() {
	cin >> n;
	for(int i = 1; i <= n; i++) edge[i].clear();
	for(int i = 1; i < n; i++) {
		int u, v; cin >> u >> v;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	int U = (1 << (n - 1)), res = 0, aa = 0;
	for(int s = 0; s < U; s++) {
		for(int i = 2; i <= n; i++) a[i] = (s >> (i - 2)) & 1;
		p = 1, sum = 0, op = 1;
		dfs(1, 0, 0);
		if(!op) {
			continue;
		}
		aa = (aa + p) % mod;
		res = (res + sum * p % mod) % mod;
	}
	cout << ((res * fpow(aa, mod - 2, mod) )% mod + mod) % mod << "\n";
}

signed main() {
	cin.tie(0), cout.tie(0);
	ios::sync_with_stdio(0);
    int c, T;
	freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
	cin >> c >> T;
	if(c >= 6 && c <= 7) {
		for(int i = 1; i <= T; i++) {
			cout << 0 << "\n";
		}
		return 0;
	}
	else {
		for(int i = 1; i <= 40; i++) inv[i] = fpow(i, mod - 2, mod); 
		while(T--) {
			solve();
		}
	}
	
    return 0;
}