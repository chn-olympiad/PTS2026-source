#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 3005;

int tc, T;

int n, k;
string s, t;

bool check() {
	for (int i = 0; i < n; i ++) if (s[i] == '1') return false;
	return true;
}

int m, v[N], w[N], dp[N][N], wh[N][N], vrev[N];

void process() {
	
	cin >> n >> k >> s, t = s;
	
	if (check()) {
		
		int now = n * (n + 1) / 2 - 1;
		if (now > k || n == 1) {
			cout << "Impossible\n";
			return;
		}
		if (now == k) {
			cout << s << "\n";
			return;
		}
		
		int p = 0;
		for (m = 1; m <= 3000; m ++) {
			p += min(m, n - 1);
			w[m] = m + 1, v[m] = p, vrev[p] = m;
			if (w[m] > k) {
				m --; break;
			}
		}
		
		memset(dp, 0x3f, sizeof dp);
		dp[0][0] = 0;
		for (int i = 1; i <= m; i ++) {
			for (int j = 0; j <= k; j ++) dp[i][j] = dp[i - 1][j], wh[i][j] = j;
			for (int j = v[i]; j <= k; j ++) {
				if (dp[i][j] > dp[i - 1][j - v[i]] + w[i]) {
					dp[i][j] = dp[i - 1][j - v[i]] + w[i];
					wh[i][j] = j - v[i];
				}
			}
		}
		
		int best = 0x3f3f3f3f, bapp = 0, bknow = 0;
		for (int app = 0; ; app ++) {
			
			int rest = dp[m][k - now];
			if (best > n + app + rest) best = n + app + rest, bapp = app, bknow = k - now;
			
			now += n - 1;
			if (now > k) break;
		}
		
		if (bapp) t += string(bapp, '0');
		int nowi = m, nowj = bknow;
		while (nowi > 0) {
			int afti = nowi - 1, aftj = wh[nowi][nowj];
			if (aftj != nowj) {
				int item = vrev[nowj - aftj];
				t += '1';
				t += string(item, '0');
			}
			nowi = afti, nowj = aftj;
		}
		cout << t << "\n";
		
		return;
	}
	if (n <= 15) {
		int actual = 0;
		for (int i = n - 1; i >= 0; i --) actual = actual * 2 + s[i] - '0';
		for (int len = n; len <= 15; len ++) {
			for (int cand = 0; cand <= (1 << len); cand ++) {
				for (int i = 0; i < len; i ++) t[len - i - 1] = (cand >> i & 1) + '0';
				int small = 0, equal = 0;
				for (int l = 0; l < len; l ++)
					for (int r = l; r < len; r ++) {
						int cmp = 2;
						for (int i = 0; i < min(n, r - l + 1); i ++) {
							if (s[i] < t[l + i]) {
								cmp = 1; break;
							} else if (s[i] > t[l + i]) {
								cmp = -1; break;
							}
						}
						if (cmp == 2) {
							if (n < r - l + 1) cmp = 1;
							else if (n > r - l + 1) cmp = -1;
							else cmp = 0;
						}
						small += (cmp == -1), equal += (cmp == 0);
					}
				if (small == k && equal) {
					for (int i = 0; i < len; i ++) cout << t[i];
					cout << "\n";
					return;
				}
			}
		}
	}
	
	cout << "Impossible\n";
	
}

int main() {
	
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	
	cin >> tc >> T;
	while (T --) process();
	
	return 0;
}