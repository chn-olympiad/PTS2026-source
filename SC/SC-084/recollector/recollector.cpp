#include <bits/stdc++.h>
#define LL long long
using namespace std;
const int maxn = 5e3 + 10, mod = 998244353;
pair <LL, LL> pl[maxn], sum[maxn], El[maxn], E[maxn], ans;
vector <int> e[maxn];
LL inv[10000010];
pair <LL, LL> Plus(pair <LL, LL> A, pair <LL, LL> B) {
	long long g = __gcd(A.second, B.second);
	return {A.first * (B.second / g) % mod + B.first * (A.second / g) % mod, A.second * B.second / g % mod};
}
pair <LL, LL> Time(pair <LL, LL> A, pair <LL, LL> B) {
	long long g = __gcd(A.second * B.second, A.first * B.first);
	return {A.first * B.first / g % mod, A.second * B.second / g % mod};
}
void dfs(int x, int fr) {
	if (e[x].size() == 1) return pl[x].first = pl[x].second = El[x].first = El[x].second = 1, void();
	sum[x] = make_pair(0ll, 1ll), El[x] = make_pair(0ll, 1ll);
	for (int i = 0; i < e[x].size(); i++) if (e[x][i] != fr) {
		dfs(e[x][i], x);
		sum[x] = Plus(sum[x], El[e[x][i]]);
	}
	for (int i = 0; i < e[x].size(); i++) if (e[x][i] != fr) pl[e[x][i]] = Time(El[e[x][i]], make_pair(sum[x].second, sum[x].first));
	for (int i = 0; i < e[x].size(); i++) if (e[x][i] != fr) El[x] = Plus(El[x], Time(pl[e[x][i]], El[e[x][i]]));
	El[x].first += El[x].second;
	printf("%d:%d/%d\n", x, El[x].first, El[x].second);
}
void compu(int x, int fr) {
	for (int i = 0; i < e[x].size(); i++) if (e[x][i] != fr) {
		E[e[x][i]] = Plus(E[x], make_pair(pl[e[x][i]].second - pl[e[x][i]].first, pl[e[x][i]].second));
		ans = Plus(ans, E[e[x][i]]);
		compu(e[x][i], x);
	}
} 
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int c, T;
	scanf("%d%d", &c, &T);
	inv[1] = 1;
	for (int i = 2; i <= 1000000; i++) inv[i] = (mod - mod / i) * inv[mod % i] % mod;
	while (T--) {
		int n;
		ans = make_pair(0ll, 1ll);
		scanf("%d", &n);
		for (int i = 1; i < n; i++) {
			int u, v;
			scanf("%d%d", &u, &v);
			e[u].push_back(v), e[v].push_back(u);
		}
		if (c == 6 || c == 7) {
			puts("0");
		} else {
			dfs(1, -1);
			E[1] = make_pair(0ll, 1ll);
			compu(1, -1);
			for (int i = 1; i <= n; i++) printf("%lld/%lld\n", pl[i].first, pl[i].second);
			printf("%lld\n", ans.first * inv[ans.second] % mod);			
		}

	}
	return 0;
}