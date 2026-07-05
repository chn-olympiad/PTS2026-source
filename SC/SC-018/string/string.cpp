#include<bits/stdc++.h>
using namespace std;
const int N = 2e5 + 10, MOD = 998244353, INF = 0x3f3f3f3f;
int n, k, c, t, cnt, dp[N], las[N], w[N], v[N];
string s;
signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> t;
	while (t--) {
		cin >> n >> k >> s;
		memset(dp, INF, sizeof(dp));
		memset(las, -1, sizeof(las));
		if(c <= 3) {
			bool ppp = 0;
			for (int j = n; j <= 15; j++) {
				for (int i = 0; i < (1 << j); i++) {
					cnt = 0;
					string t = "";
					for (int l = 0; l < j; l++) {
						if ((1 << l) & i)t += '1';
						else t += '0';
					}
					bool flag = 0;
					for (int l = 0; l < j; l++) {
						string tmp = "";
						for (int r = l; r < j; r++) {
							tmp += t[r];
							if (tmp < s)cnt++;
							else {
								if (tmp == s)flag = 1;
								break;
							}
						}
						if (cnt > k)break;
					}
					if (flag && cnt == k) {
						cout << t << endl, ppp = 1;
						break;
					}
				}
				if (ppp)break;
			}
			if (!ppp)cout << "Impossible" << endl;
		} else {
			int now = 0, tot = 0;
			cnt = n;
			now = n * (n + 1) / 2 - 1;
			if(n == 1 || now > k)puts("Impossible");
			else {
				int maxn = k - now;
				w[0] = 1, v[0] = n - 1, dp[0] = 0;
				for(int i = 1; i < n; i++) {
					w[++tot] = i + 1, v[tot] = i * (i + 1) / 2;
					if(v[tot] > maxn) {
						tot--;
						break;
					}
				}
				for(int i = 0; i <= tot; i++) {
					for(int j = v[i]; j <= maxn; j++) {
						if(dp[j] > dp[j - v[i]] + w[i]) {
							dp[j] = dp[j - v[i]] + w[i];
							las[j] = i;
						}
					}
				}
				if(dp[maxn] == INF)puts("Impossible");
				else {
					now = maxn;
					while(now) {
						if(!las[now])putchar('0'), cnt++;
						else {
							s += '1', cnt++;
							for(int i = 1; i <= w[las[now]]; i++)s += '0', cnt++;
						}
						now -= v[las[now]];
					}
					cout << s << endl;
				}
			}
		}
		
	}
	return 0;
}