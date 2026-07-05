#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
bool ST;
constexpr int N = 205, KK = 3005, bs = 80, inf = 100000000;
int n, K, a[N];
int far[N];
inline int cd(int i, int j, int k, int o) {
	// assert(i < bs && j < n + 1 && k < K + 1 && o < 2);
	return ((i * (n + 1) + j) * (K + 1) + k) << 1 | o;
}
inline void dcd(int id, int &i, int &j, int &k, int &o) {
	int tmp = id;
	o = id & 1;
	id >>= 1;
	k = id % (K + 1);
	id /= K + 1;
	j = id % (n + 1);
	i = id / (n + 1);
	// assert(tmp == cd(i, j, k, o));
}
struct node {
	int x, pre;
	// x = x << 1 | c
	inline void upd(const node &y) {
		if (x > y.x)
			*this = y;
	}
} dp[100000000];
bool ED;
struct dfa {
	int x, adi, adj;
} to[N][3];
void work() {
	cin >> n >> K;
	for (int i = 1; i <= n; i++) {
		char c;
		cin >> c;
		a[i] = c - '0';
		if (i < 2)
			continue;
		int p = far[i - 1];
		while (p && a[p + 1] != a[i])
			p = far[p];
		if (a[p + 1] == a[i])
			++p;
		far[i] = p;
	}
	for (int i = 0; i <= n; i++) {
		memset(to[i], 0, sizeof(to[i]));
		int p;
		if (i == n) {
			to[i][0].adj += n - 1;
			p = far[n];
		} else
			p = i;
		int mx = 0;
		while (p) {
			if (a[p + 1])
				++to[i][0].adi, to[i][0].adj += p + 1;
			else if (!mx)
				mx = p + 1;
			p = far[p];
		}
		if (a[p + 1])
			++to[i][0].adi, ++to[i][0].adj;
		else if (!mx)
			mx = 1;
		to[i][0].x = mx;
		if (i == n) {
			to[i][1].adj += n - 1;
			p = far[n];
		} else
			p = i;
		mx = 0;
		while (p) {
			if (!a[p + 1])
				to[i][1].adj += p;
			else if (!mx)
				mx = p + 1;
			p = far[p];
		}
		if (a[p + 1] && !mx)
			mx = 1;
		to[i][1].x = mx;
		if (i == n) {
			to[i][2].adj += n - 1;
			p = far[n];
		} else
			p = i;
		while (p) {
			to[i][2].adj += p;
			p = far[p];
		}
		/*
		cerr << i << " 0:" << to[i][0].x << ' ' << to[i][0].adi << ' ' << to[i][0].adj << '\n';
		cerr << i << " 1:" << to[i][1].x << ' ' << to[i][1].adi << ' ' << to[i][1].adj << '\n';
		cerr << i << " 2:" << to[i][2].x << ' ' << to[i][2].adi << ' ' << to[i][2].adj << '\n';
		*/
	}
	// 清空！！！！
	int mx = cd(bs - 1, n, K, 1);
	for (int i = 0; i <= mx; i++)
		dp[i].x = 0x3f3f3f3f;
	dp[cd(0, 0, 0, 0)].x = 0;
	for (int i = 0; i < bs; i++) {
		for (int k = 0; k <= K; k++) {
			for (int j = 0; j <= n; j++) {
				// cerr << i << ',' << j << ',' << k << '\n';
				int i0 = cd(i, j, k, 0), i1 = cd(i, j, k, 1);
				// assert(i0 <= mx), assert(i1 <= mx);
				if (j == n)
					dp[i1].upd(dp[i0]);
				/*
				if (dp[i0].x < 1e9)
					cerr << i << ',' << j << ',' << k << ',' << 0 << ' ' << dp[i0].x << '\n';
				if (dp[i1].x < 1e9)
					cerr << i << ',' << j << ',' << k << ',' << 1 << ' ' << dp[i1].x << '\n';
				*/
				// add0 : 
				int x0 = (dp[i0].x >> 1) + 1, x1 = (dp[i1].x >> 1) + 1;
				const dfa &t0 = to[j][0], &t1 = to[j][1];
				if (k + t0.adj + i <= K && i + t0.adi < bs) {
					// cerr << i + t0.adi << ' ' << t0.x << ' ' << k + t0.adj + i << " 0\n";
					int nxt = cd(i + t0.adi, t0.x, k + t0.adj + i, 0);
					dp[nxt].upd({x0 << 1, i0}), 
					dp[nxt | 1].upd({x1 << 1, i1});
				}
				if (k + t1.adj + i <= K && i + t1.adi < bs) {
					int nxt = cd(i + t1.adi, t1.x, k + t1.adj + i, 0);
					dp[nxt].upd({x0 << 1 | 1, i0}), 
					dp[nxt | 1].upd({x1 << 1 | 1, i1});
				}
			}
		}
	}
	node res, now;
	res.x = 0x3f3f3f3f;
	for (int i = 0; i < bs; i++)
		for (int j = 0; j <= n; j++) {
			int d = to[j][2].adj;
			if (d <= K)
				res.upd(dp[cd(i, j, K - d, 1)]);
		}
	if (res.x > 1e9) {
		cout << "Impossible\n";
		return ;
	}
	string T;
	int i, j, k, o;
	now = res;
	while (now.x) {
		T += '0' + (now.x & 1);
		// dcd(now.pre, i, j, k, o);
		// cerr << i << ',' << j << ',' << k << ',' << o << ' ' << (now.x & 1) << '\n';
		now = dp[now.pre];
	}
	reverse(T.begin(), T.end());
	// cerr << T << ' ' << res.x << '\n';
	assert(T.size() == (res.x >> 1));
	cout << T << '\n';
}
int main() {
	cin.tie(0)->sync_with_stdio(0);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, T;
	cin >> c >> T;
	while (T--)
		work();
	return 0;
}
