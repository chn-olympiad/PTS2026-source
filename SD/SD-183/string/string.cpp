#include <bits/stdc++.h>

#define int long long

using namespace std;

const int N = 1e6 + 5;

int c, T, n, k, f[3005];

char s[N], t[N];

void solve1() {
	string S = s + 1;
	for (int len = n; len <= 15; ++ len ) {
		for (int now = 0; now < (1 << len); ++ now ) {
		    for (int i = 1; i <= len; ++ i ) t[i] = '0' + (now >> (i - 1) & 1);
			bool is = false;
			for (int i = 1; i <= len - n + 1; ++ i ) {
				bool ok = true;
		        for (int j = 1; j <= n; ++ j ) ok &= s[j] == t[i + j - 1];
				if (ok) {
					is = true;
					break;
				}  
			}		
			if (!is) continue;
			int cnt = 0;
			for (int i = 1; i <= len; ++ i ) {
				string tmp;
				for (int j = i; j <= len; ++ j ) {
					tmp.push_back(t[j]);
					cnt += tmp < S;
				}
			}
			if (cnt == k) {
				for (int i = 1; i <= len; ++ i ) cout << t[i];
				cout << '\n';
				return;
			}
		}
	}
	cout << "Impossible" << '\n';
	return;
}

int Get (int len) {
	if (len < n) return len * (len + 1) / 2;
	int res = (len - (n - 1) + 1) * (n - 1);
	len -= (len - (n - 1) + 1);
	return res + len * (len + 1) / 2;
}

int dfs (int i) {
	if (i > k) return 1e18;
	if (f[i] != -1) return f[i];
	int ans = 1e18;
	for (int len = 1; len <= 3000; ++ len ) {
		if (i + Get(len) == k) return f[i] = len;
		if (i + Get(len) > k) break;
		ans = min(ans, len + 1 + dfs(i + Get(len)));
	}//cout << i << ' ' << ans << endl; 
	return f[i] = ans;
}

void output (int i) {
	for (int len = 1; len <= 3000; ++ len ) {
		if (i + Get(len) == k) {
			for (int j = 1; j <= len; ++ j ) cout << 0;
			return;
		} 
		if (i + Get(len) > k) break;
		if (len + 1 + dfs(i + Get(len)) == dfs(i)) {
			for (int j = 1; j <= len; ++ j ) cout << 0;
			cout << 1;
			output(i + Get(len));
			return;
		}
	}
	return;
}

void solve2() {
	memset(f, -1, sizeof(f));
	int minn = 1e18;
	for (int i = n; i <= 3000; ++ i ) {
		if (Get(i) == k) {
			for (int j = 1; j <= i; ++ j ) cout << 0;
			cout << '\n';
			return;
		}
		minn = min(minn, i + 1 + dfs(Get(i)));
	}
	if (minn > 1e9) {
		cout << "Impossible" << '\n';
		return;
	}
	for (int i = n; i <= 3000; ++ i ) {
		if (i + 1 + dfs(Get(i)) == minn) {
			for (int j = 1; j <= i; ++ j ) cout << 0;
			cout << 1;
			output(Get(i));
			cout << '\n';
			return;
		}
	} 
	return;
}

int F[2005][2005][2];

int Get (int i, int len) {
	if (len < n) return (i + (i - len + 1)) * len / 2;
	int res = (len - n + 1) * (n - 1);
	int ct = len - n + 1;
	len -= len - n + 1;
	i -= ct;
	return res + (i + (i - len + 1)) * len / 2;
}

int dfs (int i, int j, int k) {
	if (j < 0) return 0;
	if (j == 0) return k && (i == 0);
	if (i == 0) return 0;
	if (F[i][j][k] != -1) return F[i][j][k];
	int ans = dfs(i - 1, j - i, k);
	ans |= (j == Get(i) && (k || i >= n));
	if (ans) {
//		cout << i << ' ' << j << ' ' << k << ' ' << ans << endl;
		return F[i][j][k] = ans;
	}
	for (int len = 1; len < i; ++ len ) {
		if (j - Get(i, len) < 0) break;
		ans |= dfs(i - len - 1, j - Get(i, len) - (i - len), k | (len >= n));
	}
//	cout << i << ' ' << j << ' ' << k << ' ' << ans << endl;
	return F[i][j][k] = ans;
}

void output (int i, int j, int k) {
	if (j == 0) return;
	int ans = dfs(i - 1, j - i, k);
	if (ans) {
		cout << 0;
		output(i - 1, j - i, k);
		return;
	}
	ans |= (j == Get(i) && (k || i >= n));
	if (ans) {
		for (int t = 1; t <= i; ++ t ) cout << 1;
		return;
	}
	for (int len = 1; len < i; ++ len ) {
		if (j - Get(i, len) < 0) break;
		ans |= dfs(i - len - 1, j - Get(i, len) - (i - len), k | (len >= n));
		if (ans) {
			for (int t = 1; t <= len; ++ t ) cout << 1;
			cout << 0;
			output(i - len - 1, j - Get(i, len) - (i - len), k | (len >= n));
			return;
		}
	}
	return;
}

void solve3() {
	memset(F, -1, sizeof(F));
	for (int i = n; i <= 2000; ++ i ) {
		if (dfs(i, k, 0)) {
			output(i, k, 0);
			cout << '\n';
			return;
		}
	}
	cout << "Impossible" << '\n';
	return;
}

signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios :: sync_with_stdio(0), cin.tie(0), cout.tie(0);
	
	cin >> c >> T;
	
	while (T -- ) {
		cin >> n >> k >> s + 1;
		if (c <= 3) {
			solve1();
		} else if (c <= 6) {
			if (n == 1) {
				cout << "Impossible" << '\n';
				continue;
			}
			solve2();
		} else {
			solve3();
		}
	}
	
	return 0;
}
