#include <bits/stdc++.h>
using namespace std;
const int inf = 1e9;
string s;
int c, t, n, k, m, dp[3005], pre[3005];
int calc(string t) {
	bool fl = 1;
	for(int i = 0; i < m; i++) {
		for(int j = i; j < i + n; j++)
			if(t[j] != s[j - i])
				goto F;
		fl = 0;
		break;
		F:;
	}
	if(fl)
		return inf;
	int cnt = 0;
	for(int i = 0; i < m; i++) {
		string tmp;
		for(int j = i; j < m; j++) {
			tmp += t[j];
			if(tmp >= s)
				break;
			if(++cnt > k)
				return cnt;
		}
	}
	return cnt;
}
void print(int k) {
	if(!k)
		return;
	cout << 1;
	for(int i = 0; i < pre[k]; i++)
		cout << 0;
	return print(k - 1ll * pre[k] * (pre[k] + 1) / 2);
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> t;
	while(t--) {
		cin >> n >> k >> s, fill(dp, dp + k + 1, inf), dp[0] = 0;
		if(c > 3 && c < 7) {
			for(int i = 1; i < n && 1ll * i * (i + 1) / 2 <= k; i++) {
				auto tmp = 1ll * i * (i + 1) >> 1;
				for(int j = tmp; j <= k; j++)
					if(dp[j] > dp[j - tmp] + i + 1)
						dp[j] = dp[j - tmp] + i + 1, pre[j] = i;
			}
			auto ans = inf, p = 0;
			auto s = 1ll * (n - 2) * (n - 1) >> 1;
			for(int c = n; 1ll * (n - 1) * c - s <= k; c++) {
				auto tmp = k - (n - 1) * c + s;
				if(tmp <= k && dp[tmp] + c < ans)
					ans = dp[tmp] + c, p = c;
			}
			if(ans < inf) {
				for(int i = 0; i < p; i++)
					cout << 0;
				print(k - (n - 1) * p + s), cout << '\n';
			}
			else
				cout << "Impossible\n";
			goto f;
		}
		for(m = n; m <= 18; m++) {
			int mn = inf;
			for(int i = 0; i < (1 << m); i++) {
				string t;
				for(int j = 0; j < m; j++)
					t += '0' + (i >> j & 1);
				int tmp = calc(t);
				mn = min(mn, tmp);
				if(tmp == k) {
					for(int j = 0; j < m; j++)
						cout << (i >> j & 1);
					cout << '\n';
					goto f;
				}
			}
			if(mn > k) {
				cout << "Impossible\n";
				goto f;
			}
		}
		cout << "Impossible\n";
		f:;
	}
	return 0;
}