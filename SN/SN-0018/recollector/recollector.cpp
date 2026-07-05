// SN-0018 高新一中 柏鹭鸣 BLM billtun ^_^ 
#include <bits/stdc++.h>
#define MOD 998244353
#define ll long long
#define Maxn 5005

using namespace std;

ll SubId, T;
ll n, res = 0;
ll fa[Maxn], siz[Maxn];
ll s[Maxn], t[Maxn];
ll p[Maxn][Maxn];
vector<ll> v[Maxn];

ll qpow(ll a, ll b) {
	ll res = 1;
	while (b) {
		if (b & 1) { res = res * a % MOD; }
		a = a * a % MOD, b >>= 1;
	} return res;
}

void init() {
	res = 0;
	for (ll i = 0; i <= n; i ++) {
		vector<ll>().swap(v[i]);
	}
	memset(siz, 0, sizeof siz);
	memset(fa, 0, sizeof fa);
	memset(p, 0, sizeof p);
	memset(s, 0, sizeof s);
}

void dfs(ll x) {
	siz[x] = 1;
	if ((ll)v[x].size() == 1 && x != 1) {
		p[x][1] = 1;
		return ;
	}
	
	for (int i = 0; i < (int)v[x].size(); i ++) {
		int to = v[x][i];
		if (to == fa[x]) { continue; }
		fa[to] = x, dfs(to);
		siz[x] += siz[to];
		res += siz[to];
	}
	
	res %= MOD;
	for (int i = 0; i < (int)v[x].size(); i ++) {
		int to = v[x][i];
		if (to == fa[x]) { continue; }
		
		memset(s, 0, sizeof s);
		memset(t, 0, sizeof t);
		s[0] = 1;
		for (int j = 0; j < (int)v[x].size(); j ++) {
			int tmp = v[x][j];
			if (tmp == fa[x] || i == j) {
				continue;
			}
			
			for (int l = 0; l <= siz[tmp]; l ++) {
				if (p[tmp][l] == 0) { continue; }
				for (int k = l; k <= siz[x]; k ++) {
					t[k] = (t[k] + s[k - l] * p[tmp][l] % MOD) % MOD;
				}
			} // wait to be fast 
			
			for (int k = 0; k <= siz[x]; k ++) {
				s[k] = t[k], t[k] = 0;
			}
		}
		
		for (int j = 1; j <= siz[to]; j ++) {
			if(p[to][j] == 0) { continue; }
			for (int k = 0; k < siz[x]; k ++) {
				if(s[k] == 0) { continue; }
				res = (res - (siz[to] * p[to][j] % MOD * j % MOD * qpow(k + j, MOD - 2) % MOD * s[k] % MOD) % MOD + MOD) % MOD;
				p[x][j + 1] = (p[x][j + 1] + p[to][j] % MOD * j % MOD * qpow(k + j, MOD - 2) % MOD * s[k] % MOD) % MOD;
			}
		}
	}
}

void Main() {
	cin >> n, init();
	for (ll i = 1, a = 0, b = 0; i < n; i ++) {
		cin >> a >> b;
		v[a].push_back(b);
		v[b].push_back(a);
	} fa[1] = 0, dfs(1);
	cout << res << "\n";
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0); cin >> SubId >> T;
	while (T --) { Main(); }
	return 0;
}
