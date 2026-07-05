#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,j,k) for(int i=(j);i<=(k);i++)
#define per(i,j,k) for(int i=(j);i>=(k);i--)
inline int read();
const int N = 5010, mod = 998244353;
int c, t, n;
int h[N], e[N * 2], ne[N * 2], idx;
void add(int a, int b) {
	idx++;
	e[idx] = b, ne[idx] = h[a], h[a] = idx;
}
struct fs {
	int fm, fz;
};
fs mul(fs x, fs y) {
	x.fm *= y.fm;
	x.fz *= y.fz;
	int gd = __gcd(x.fm, x.fz);
	x.fm /= gd, x.fz /= gd;
	return x;
}
fs mul(fs x, int y) {
	fs ny = {1, y};
	return mul(x, ny);
}
fs add(fs x, fs y) {
	x.fz = x.fz * y.fm + y.fz * x.fm;
	x.fm = x.fm * y.fm;
	int gd = __gcd(x.fm, x.fz);
	x.fm /= gd, x.fz /= gd;
	return x;
}
fs dda(fs x, fs y) {
	y.fz = -y.fz;
	return add(x, y);
}
fs div(fs x, fs y) {
	swap(y.fz, y.fm);
	return mul(x, y);
}
fs f[N], ans;
int sz[N];
void dfs(int u, int fa) {
	f[u] = {1, 1}, sz[u] = 1;
	fs sum = {1, 0};
	for (int i = h[u]; i; i = ne[i]) {
		int v = e[i];
		if (v == fa) continue;
		dfs(v, u);
		sum = add(sum, f[v]);
		sz[u] += sz[v];
	}
	if (sum.fz > 0) {
		for (int i = h[u]; i; i = ne[i]) {
			int v = e[i];
			if (v == fa) continue;
			fs p = div(dda(sum, f[v]), sum);
			f[u] = add(f[u], mul(div(f[v], sum), f[v]));
			ans = add(ans, mul(p, sz[v]));
		}
	}
	return;
}
int qpow(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) res = res * a % mod;
		a = a * a % mod;
		b /= 2;
	}
	return res;
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	c = read(), t = read();
	while (t--) {
		n = read();
		rep(i, 1, n) h[i] = 0;
		ans = {1, 0};
		bool flag=true;
		rep(j, 1, n - 1) {
			int u = read(), v = read();
			if(u!=v-1) flag=false;
			add(u, v);
			add(v, u);
		}
		if(flag){
			cout<<0<<endl;
			continue;
		}
		dfs(1, 0);
		cout << (int)(ans.fz * qpow(ans.fm, mod - 2) % mod) << endl;
	}
	return 0;
}
inline int read() {
	int f = 1, w = 0, ch = getchar();
	for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = -1;
	for (; isdigit(ch); ch = getchar()) w = w * 10 + (ch ^ 48);
	return f * w;
}
