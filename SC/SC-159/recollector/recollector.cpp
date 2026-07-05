#include <bits/stdc++.h>

#define rep(i, s, e) for(int i = s; i <= (e); ++i)
#define _rep(i, s, e) for(int i = s; i >= (e); --i)
#define fep(i, s, e) for(int i = s; i < (e); ++i)
#define _fep(i, s, e) for(int i = s; i > (e); --i)

// #define int long long
#define pii pair<int, int>

using namespace std;

constexpr int inf = numeric_limits<int>::max() >> 1;
constexpr int ninf = numeric_limits<int>::min() >> 1;
constexpr int mod = 998244353;
constexpr double eps = 1e-9;

int inv[5005], n, ans, sz[5005], dep[5005], dp[5005][5005], pre[5005][5005], suf[5005][5005], presum[5005], sufsum[5005], cur, f[5005], tmp;
vector<int> tt[5005], to[5005];

void M(int &x) {
	x -= (x >= mod ? mod : 0);
	return;
}

void dfs(int u, int fa) {
	sz[u] = 1, dep[u] = 0;
	for(int v : tt[u]) {
		if(v == fa) continue;
		to[u].push_back(v);
		dfs(v, u);
		sz[u] += sz[v];
		dep[u] = max(dep[u], dep[v]);
	}
	++dep[u];
	return;
}

void dfs(int u) {
	if(not to[u].size()) {
		dp[u][1] = 1;
		return;
	}
	for(int v : to[u]) {
		dfs(v);
	}
	if((int)to[u].size() == 1) {
		rep(j, 1, dep[u]) {
			dp[u][j] = dp[to[u][0]][j - 1];
		}
		return;
	}
	int sum0, sum1, res;
	sum0 = 0;
	fep(i, 0, (int)to[u].size()) {
		if(sum0) {
			rep(j, 1, sum0) {
				rep(k, 1, dep[to[u][i]]) {
					M(pre[cur + i][j + k] += 1ll * pre[cur + i - 1][j] * dp[to[u][i]][k] % mod);
				}
			}
		} else {
			rep(j, 1, dep[to[u][i]]) {
				pre[cur + i][j] = dp[to[u][i]][j];
			}
		}
		sum0 += dep[to[u][i]];
		presum[cur + i] = sum0;
	}
	sum0 = 0;
	_rep(i, (int)to[u].size() - 1, 0) {
		if(sum0) {
			rep(j, 1, sum0) {
				rep(k, 1, dep[to[u][i]]) {
					M(suf[cur + i][j + k] += 1ll * suf[cur + i + 1][j] * dp[to[u][i]][k] % mod);
				}
			}
		} else {
			rep(j, 1, dep[to[u][i]]) {
				suf[cur + i][j] = dp[to[u][i]][j];
			}
		}
		sum0 += dep[to[u][i]];
		sufsum[cur + i] = sum0;
	}
	fep(i, 0, (int)to[u].size()) {
		if(i == (int)to[u].size() - 1) {
			sum0 = presum[cur + i - 1];
			rep(j, 1, sum0) {
				f[j] = pre[cur + i - 1][j];
			}
		} else if(i) {
			sum0 = presum[cur + i - 1];
			sum1 = sufsum[cur + i + 1];
			rep(j, 1, sum0 + sum1) {
				f[j] = 0;
			}
			rep(j, 1, sum0) {
				rep(k, 1, sum1) {
					M(f[j + k] += 1ll * pre[cur + i - 1][j] * suf[cur + i + 1][k] % mod);
				}
			}
			sum0 += sum1;
		} else {
			sum0 = sufsum[cur + i + 1];
			rep(j, 1, sum0) {
				f[j] = suf[cur + i + 1][j];
			}
		}
//		rep(j, 1, sum0) {
//			printf("u = %d, i = %d, f[%d] = %d\n", u, i, j, f[j]);
//		}
		res = 0;
		rep(j, 1, sum0) {
			rep(k, 1, dep[to[u][i]]) {
				tmp = 1ll * f[j] * dp[to[u][i]][k] % mod * k % mod * inv[j + k] % mod;
//				printf("u = %d, i = %d, j = %d, k = %d, tmp = %d\n", u, i, j, k, tmp);
				M(res += tmp);
				M(dp[u][k + 1] += tmp);
			}
		}
		M(res = mod + 1 - res);
//		printf("cut (%d, %d) : %d\n", u, to[u][i], res);
		M(ans += 1ll * sz[to[u][i]] * res % mod);
	}
//	rep(j, 1, dep[u]) {
//		printf("dp[%d][%d] = %d\n", u, j, dp[u][j]);
//	}
	cur += to[u].size();
	return;
}

void solve() {
	cin >> n;
	ans = cur = 0;
	rep(i, 1, n) {
		tt[i].clear();
		to[i].clear();
	}
	rep(i, 0, n) {
		rep(j, 0, n) {
			dp[i][j] = 0;
			pre[i][j] = 0;
			suf[i][j] = 0;
		}
	}
	fep(i, 1, n) {
		int u, v; cin >> u >> v;
		tt[u].push_back(v);
		tt[v].push_back(u);
	}
	dfs(1, 0);
	dfs(1);
	cout << ans << '\n';
	return;
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	inv[1] = 1;
	rep(i, 2, 5000) {
		inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
	}
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int c, T; cin >> c >> T;
	while(T--) solve();
	return 0;
}

/*
Win@2026SX_Day1#AK!

时过境迁，小 B 回到了他梦寐以求，却又折戟沉沙的省选赛场。
但他关于算法竞赛的记忆还有多少呢？
其中又有多少最为珍贵的记忆值得去珍惜呢？
小 B 是一个对算法竞赛充满热情，乐于探索的人。
而对他来说，最珍贵的记忆便是学习算法时对其进行各种修改、实验，尝试得到一些新成果的日子吧。
小 B 想请你陪他一起，去找寻这些珍贵的记忆。

log
8:30 开题
9:15 会了，开写
9:19 又不会了
9:29 会 O(n^3) 了
9:31 哦这个东西是不是 O(n^2) 的，先写一下
9:36 手模一下样例先
9:41 手模半天终于对了，开写
9:42 为啥这电脑有 10s+ 的运行前摇，跟你爆了
10:25 把前摇修了
10:36 过小样例了，刚挂在没预处理 inv（之前写了又被误删了）
10:37 WA on test 2 :(
10:44 哦哦我是唐，度数为一的特判有点问题
10:47 过所有样例了
13:26 笑点解析：大样例接近于链，那这东西是不是 O(n^3) 的啊，不管了
*/