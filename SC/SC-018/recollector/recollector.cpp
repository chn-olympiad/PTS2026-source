#include<bits/stdc++.h>
using namespace std;
const int N = 5010, MOD = 998244353, INF = 0x3f3f3f3f;
int qpow(int a, int b) {
	int r = 1;
	while(b) {
		if(b & 1)r = (1ll * r * a) % MOD;
		a = (1ll * a * a) % MOD;
		b >>= 1;
	}
	return r;
}
int c, t, dp[N][N], head[N], tot, n, siz[N], inv[N * N >> 1], ans;
struct Edge {
	int to, nxt;
} e[N << 1];
void add(int u, int v) {
	e[++tot].to = v;
	e[tot].nxt = head[u];
	head[u] = tot;
}
map<int, int>emp;
void dfs(int pos, int fa) {
	siz[pos] = 1;
	vector<int>son;
	son.push_back(0);
	for (int i = head[pos]; i; i = e[i].nxt) {
		if (e[i].to == fa)continue;
		dfs(e[i].to, pos);
		siz[pos] += siz[e[i].to];
		son.push_back(e[i].to);
	}
	vector<map<int, int> >mp, pm;
	mp.push_back(emp), pm.push_back(emp);
	mp[0][0] = 1;
	for(int i = 1; i < son.size(); i++) {
		mp.push_back(emp), pm.push_back(emp);
		for(int j = 1; j <= n; j++) {
			if(!dp[son[i]][j])continue;
			for(auto it = mp[i - 1].begin(); it != mp[i - 1].end(); it++) {
				pair<int, int>tmp = (*it);
				mp[i][tmp.first + j] = (mp[i][tmp.first + j] + 1ll * tmp.second * dp[son[i]][j]) % MOD;
			}
		}
	}
	pm.push_back(emp);
	pm[son.size()][0] = 1;
	for(int i = son.size() - 1; i >= 1; i--) {
		for(int j = 1; j <= n; j++) {
			if(!dp[son[i]][j])continue;
			for(auto it = pm[i + 1].begin(); it != pm[i + 1].end(); it++) {
				pair<int, int>tmp = (*it);
				pm[i][tmp.first + j] = (pm[i][tmp.first + j] + 1ll * tmp.second * dp[son[i]][j]) % MOD;
			}
		}
	}
	int rem = ans;
	for(int i = 1; i < son.size(); i++) {
		map<int, int>now;
		for(auto iti = mp[i - 1].begin(); iti != mp[i - 1].end(); iti++)
			for(auto itj = pm[i + 1].begin(); itj != pm[i + 1].end(); itj++) {
				pair<int, int>p1 = (*iti), p2 = (*itj);
				now[p1.first + p2.first] = (now[p1.first + p2.first] + 1ll * p1.second * p2.second) % MOD;
			}
		for(int j = 1; j <= n; j++) {
			if(!dp[son[i]][j])continue;
			for(auto it = now.begin(); it != now.end(); it++) {
				pair<int, int>tmp = (*it);
				int ppp = (1ll * dp[son[i]][j] * tmp.second) % MOD;
				ppp = (1ll * ppp * inv[tmp.first + j]) % MOD;
				dp[pos][j + 1] = (dp[pos][j + 1] + 1ll * ppp * j) % MOD;
				ppp = (1ll * ppp * tmp.first) % MOD;
				ans = (ans + 1ll * ppp * siz[son[i]]) % MOD;
//				cout<<"_____"<<endl;
//				cout<<son[i]<<" "<<j<<" "<<tmp.first<<" "<<(1ll * ppp * siz[son[i]]) % MOD<<endl;
//				cout<<dp[son[i]][j]<<" "<<tmp.second<<" "<<inv[tmp.first + j]<<" "<<tmp.first<<" "<<siz[son[i]]<<endl;
			}
		}
	}
	if(son.size() == 1)dp[pos][1] = 1;
//	for(int i = 1; i <= 1500; i++) {
//		if(dp[pos][i]) {
//			cout<<pos<<" "<<i<<" "<<dp[pos][i]<<endl;
//		}
//	}
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> t;
	int amn = 1501;
	if(c >= 17)amn = 5001;
	for(int i = 1; i <= amn * amn / 2; i++)inv[i] = qpow(i, MOD - 2);
	while (t--) {
		memset(dp, 0, sizeof(dp));
		memset(head, 0, sizeof(head));
		ans = tot = 0;
		cin >> n;
		for (int i = 1; i < n; i++) {
			int u, v;
			cin >> u >> v;
			add(u, v), add(v, u);
		}
		dfs(1, 0);
		if(ans < 0)ans += MOD;
		cout << ans << endl;
	}
	return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/