#include <bits/stdc++.h>
#define mod % 998244353
#define add + 998244353
constexpr long long fpow(long long x, long long y, long long res = 1) {
	return y ? fpow(x * x mod, y >> 1, y & 1 ? res * x mod : res) : res;
}
namespace bag {
	int z;
	long long v[10240], rv[10240];
	void push(const int *d, int dz) {
		for(int i = z; i < z + dz - 1; i++)
			v[i] = 0;
		for(int i = z - 1; i >= 0; i--) {
			long long u = v[i];
			v[i] = 0;
			for(int j = 0; j < dz; j++)
				v[i + j] = (v[i + j] + u * d[j]) mod;
		}
		z += dz - 1;
	}
	void pop(const int *d, int dz) {
		while(dz > 1 && d[dz - 1] == 0)
			dz--;
		long long idb = fpow(d[dz - 1], add - 2);
		for(int i = z - dz; i >= 0; i--) {
			long long u = (-v[i + dz - 1] * idb mod add) mod;
			for(int j = 0; j < dz; j++)
				v[i + j] = (v[i + j] + u * d[j]) mod;
			rv[i] = u ? -u add : 0;
		}
		z -= dz - 1;
		for(int i = 0; i < z; i++)
			v[i] = rv[i];
	}
	void clear() {
		z = 1, v[0] = 1;
	}
}
int T, n, d[5120], siz[5120], f[5120][5120];
long long inv[10240], ans;
std::basic_string<int> g[5120];
void prepare() {
	inv[1] = 1;
	for(int i = 2; i < 10240; i++)
		inv[i] = inv[add % i] * (add - add / i) mod;
//	printf("inv: %lld %lld %lld\n", inv[1], inv[2], inv[3]);
}
void DFSd(int x, int F) {
	d[x] = 0, siz[x] = 1;
	if(F)
		g[x].erase(std::find(g[x].begin(), g[x].end(), F));
	for(int y : g[x])
		DFSd(y, x), d[x] = std::max(d[x], d[y]), siz[x] += siz[y];
	d[x]++, std::sort(g[x].begin(), g[x].end(), [](int a, int b) -> bool {
		return d[a] > d[b];
	});
}
void DFSf(int x) {
	if(g[x].empty()) {
		f[x][1] = 1;
		return;
	}
	for(int y : g[x])
		DFSf(y);
	bag::clear();
	for(int I = 1, y; I < g[x].size(); I++)
		y = g[x][I], bag::push(f[y], d[y] + 1);
	for(int I = 0, y; I < g[x].size(); I++) {
		y = g[x][I];
		if(I)
			bag::pop(f[y], d[y] + 1);
	//	printf("x = %d y = %d bag:\n    ", x, y);
	//	for(int i = 0; i < bag::z; i++)
	//		printf("%lld ", bag::v[i]);
	//	printf("\n");
		{
			using namespace bag;
			for(int j = 1; j <= d[y]; j++)
				for(int i = 0; i < z; i++) {
					long long p = f[y][j] * v[i] mod * j mod * inv[j + i] mod;
				//	printf(" >> p %d %d = %lld\n", j, i, p);
					f[x][j + 1] = (f[x][j + 1] + p) mod,
					ans = (ans - p * siz[y] mod add) mod;
				}
		}
		bag::push(f[y], d[y] + 1);
	}
}
int main() {
	freopen("recollector.in", "rb", stdin);
	freopen("recollector.out", "wb", stdout);
	prepare();
	for(scanf("%*d%d", &T); T--; ) {
		scanf("%d", &n);
		for(int i = 1, u, v; i < n; i++)
			scanf("%d%d", &u, &v), g[u] += v, g[v] += u;
		ans = 0, DFSd(1, 0), DFSf(1);
		for(int i = 2; i <= n; i++)
			ans = (ans + siz[i]) mod;
		printf("%lld\n", ans);
	//	for(int i = 1; i <= n; i++, printf("\n"))
	//		for(int j = 0; j <= d[i]; j++)
	//			printf("%d ", f[i][j]);
		for(int i = 1; i <= n; i++)
			for(int j = 0; j <= n; j++)
				f[i][j] = 0;
		for(int i = 1; i <= n; i++)
			g[i].clear();
	}
	return 0;
}
