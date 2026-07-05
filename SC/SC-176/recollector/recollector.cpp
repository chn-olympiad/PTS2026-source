#include <cstdio>
#include <algorithm>
#include <vector>
typedef long long ll;
const int N = 5005, Q = 998244353;
ll qpow(ll base, ll up) {
	ll ret = 1;
	while (up) {
		if (up & 1) ret = ret * base % Q;
		base = base * base % Q;
		up >>= 1;
	}
	return ret;
}
int test_case, T;
int n;
std::vector<int> G[N];
bool leafy[N];
int choose[N], siz[N], fa[N];
ll len[N];
ll ans;
void dfs(int u) {
	leafy[u] = 1;
	siz[u] = 1;
	for (const int& v : G[u])
		if (v != fa[u]) {
			fa[v] = u;
			dfs(v);
			siz[u] += siz[v], leafy[u] = 0;
		}
}
ll sum_wp, prob;
void calc_dfs(int u) {
	if (leafy[u]) {
		len[u] = 1;
		return ;
	}
	ll sum_len = 0;
	for (int v : G[u])
		if (v != fa[u]) {
			if (v != choose[u])
				(sum_wp += siz[v]) %= Q;
			calc_dfs(v);
			sum_len += len[v];
		}
	prob = prob * len[choose[u]] % Q * qpow(sum_len, Q - 2) % Q;
	len[u] = len[choose[u]] + 1;
}
void enum_dfs(int u) {
	if (u > n) {
		sum_wp = 0, prob = 1;
		calc_dfs(1);
		(ans += prob * sum_wp) %= Q;
		return ;
	}
	if (leafy[u])
		enum_dfs(u + 1);
	else {
		for (const int& v : G[u]) {
			if (v != fa[u]) {
				choose[u] = v;
				enum_dfs(u + 1);
			}
		}
	}
}
namespace Luck {
	ll sum_len[N];
	void len_dfs(int u) {
		if (leafy[u]) {
			len[u] = 1;
			return ;
		}
		len[u] = 0;
		sum_len[u] = 0;
		for (int v : G[u])
			if (v != fa[u]) {
				len_dfs(v);
				sum_len[u] += len[v];
			}
		for (int v : G[u])
			if (v != fa[u]) {
				len[u] += (len[v] + 1) * len[v] % Q * qpow(sum_len[u], Q - 2) % Q;
				len[u] %= Q;
			}
	}
	ll lucky_ans = 0;
	void lucky_dfs(int u) {
		for (int v : G[u])
			if (v != fa[u]) {
				lucky_dfs(v);
				lucky_ans += siz[v] * (sum_len[u] - len[v]) % Q * qpow(sum_len[u], Q - 2) % Q;
				lucky_ans %= Q;
			}
	}
	ll solve() {
		len_dfs(1);
		lucky_ans = 0;
		lucky_dfs(1);
		return (lucky_ans % Q + Q) % Q;
	}
}
int main() {
	//qwq
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%d%d", &test_case, &T);
	if (test_case == 6 || test_case == 7) {
		while (T--)
			puts("0");
	} else if (test_case <= 5) {
		while (T--) {
			scanf("%d", &n);
			for (int i = 1; i <= n; i++)
				G[i].clear(), fa[i] = 0;
			for (int i = 2, u, v; i <= n; i++) {
				scanf("%d%d", &u, &v);
				G[u].push_back(v);
				G[v].push_back(u);
			}
			ans = 0;
			dfs(1);
			enum_dfs(1);
			printf("%lld\n", ans);
		}
	} else {
		while (T--) {
			scanf("%d", &n);
			for (int i = 1; i <= n; i++)
				G[i].clear(), fa[i] = 0;
			for (int i = 2, u, v; i <= n; i++) {
				scanf("%d%d", &u, &v);
				G[u].push_back(v);
				G[v].push_back(u);
			}
			dfs(1);
			printf("%lld\n", Luck::solve());
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
/*
LHSX 2026 - KaoShengMiHuoXingWeiDaShang:
Pt.1 Day 1 @2026/3/7
- 8:34
Password: Win@2026SX_Day1#AK!
Oh, what a nice wish.
Open T1, oh, recaller.
- 9:23
Sleep for a while, notice that case 6,7 is 0.
+ 8pts.
- 11:07
I should write bf for this problem.
For example, dfs each edge.
- 11:26
Oh it successfully pass sample[1,2] without any debuging.
+ 20pts.
Ok, what to do next?

T2 is so difficult, including Type B & C.
No way I can get pts more than B & C on T2, 'cause, it's just
too weird and, uh, I don't like string-string-problem.
And, T3, to be honest, I think m == 2 should be a gettable level
cause it's got only 12pts.
Got a little hope on type B, too.
but n is so small doesn't seems like a FenLeiTaoLun, if it's complexity is
mysterious, then no way I can get pts.
Then finally, T1, but no more "Special" score to get, the only step to do next
is to think about a Dp formula.
Ok this is what I'm facing now.

- 11:45
1h 45m left, my decision is...
Go T3, and then back to T1.

- 11:53
Oh come on, think up with something...

- 12:18
I can do nothing, so I write a fake algo.
That's all, 55pts, I guess this is the end.
Why I'm here, sometimes I ask.
Did I make up all of these?
Or, or, .
As you can see, nothing I need now.
Wanna go to get some fries.
Yes, I'm here.
*/