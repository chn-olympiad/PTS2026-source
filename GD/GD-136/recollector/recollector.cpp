/*
复杂度瓶颈：对每条边左右都要卷积，O(n^3) 
可以插入、删除吗？ 
*/
#include <bits/stdc++.h>

using namespace std;	
typedef long long ll;
typedef pair<int, int> pii;
#define pb push_back
#define fi first
#define se second
const int N = 5005, mod = 998244353;

	bool debug = 0;
ll fpow(ll a, ll b = mod - 2, ll p = mod) {
	ll mul = 1;
	while (b) {
		if (b & 1)
			mul = mul * a % p;
		a = a * a % p;
		b >>= 1;
	}
	return mul;
}
ll fac[N], ifac[N], inv[N];

int n;
vector<int> e[N];
ll val[N];
int sz[N], psz[N], ssz[N], d[N];

ll f[N][N], tmp[N];
ll pfx[N][N], suf[N][N];
//pfx[i][j]:i的父亲处，到i的前缀，重链长度和为j的概率？ 
ll S[N][N];
//空间O(n^2) 

int conv(int x, int y) { //把pfx[x]和suf[y]卷到tmp里 
	int lim;
	if (x == -1 && y == -1) {
		tmp[0] = 1;
		lim = 0;
	}
	else if (x == -1) {
		for (int j = 0; j <= ssz[y]; j++)
			tmp[j] = suf[y][j];
		lim = ssz[y];
	}
	else if (y == -1) {
		for (int j = 0; j <= psz[x]; j++)
			tmp[j] = pfx[x][j];
		lim = psz[x];
	}
	else {
		for (int i = 0; i <= psz[x]; i++)
			for (int j = 0; j <= ssz[y]; j++)
				(tmp[i + j] += pfx[x][i] * suf[y][j]) %= mod;
		lim = psz[x] + ssz[y];
	}
	return lim;
}

ll ttmp[N];
void poly_mul(int lim, int x) { //tmp乘以f[x][] 
	for (int i = 0; i <= lim; i++)
		for (int j = 0; j <= d[x]; j++)
			(ttmp[i + j] += tmp[i] * f[x][j]) %= mod;
	for (int i = 0; i <= (lim + d[x]); i++) {
		tmp[i] = ttmp[i];
		ttmp[i] = 0;
	}
}
int poly_div(int lim, int x) { //tmp除以f[x][] 
	int cnt1 = 0, cnt2 = 0;
	int pp = 0;
	pp = 0;
	while (pp <= d[x] && f[x][pp] == 0)
		pp++, cnt2++;
	//除以 x^{cnt2}
	for (int i = cnt2; i <= lim; i++) {
		for (int j = cnt2 + 1; j <= d[x] && j <= i; j++) {
			tmp[i] -= f[x][j] * ttmp[i - j];
			if (tmp[i] < 0)
				tmp[i] = tmp[i] % mod + mod;
		}
		ttmp[i - cnt2] = tmp[i] * (tmp[i] == 0 ? 0 : fpow(f[x][cnt2])) % mod;
	}
	for (int i = 0; i <= lim; i++) {
		tmp[i] = ttmp[i];
		ttmp[i] = 0;
	}
	return cnt2;
}

void srh(int x, int pr) {
	if (!e[x].empty()) {
		for (int i = 0; i < e[x].size() - 1; i++)
			if (e[x][i] == pr)
				swap(e[x][i], e[x].back());
		if (e[x].back() == pr)
			e[x].pop_back();
	}
//	return ;
	if (e[x].size() == 0)
		f[x][0] = 1;
	sz[x] = 0;
	for (int p = 0; p < e[x].size(); p++) {
		int i = e[x][p];
		
		srh(i, x);
		d[x] = max(d[x], d[i]);
		psz[i] = p == 0 ? sz[i] : psz[e[x][p - 1]] + sz[i];
		
		if (p == 0) {
			for (int j = 0; j <= sz[i]; j++)
				pfx[i][j] = f[i][j];
		}
		else {
			for (int j = 0; j <= sz[x]; j++)
				for (int k = 0; k <= sz[i]; k++)
					(pfx[i][j + k] += pfx[e[x][p - 1]][j] * f[i][k]) %= mod;
		}
		sz[x] += sz[i];
	}
	d[x]++;
	
	sz[x] = 0;
	for (int p = e[x].size() - 1; p >= 0; p--) {
		int i = e[x][p];
		ssz[i] = p == e[x].size() - 1 ? sz[i] : ssz[e[x][p + 1]] + sz[i];
		if (p == e[x].size() - 1) {
			for (int j = 0; j <= sz[i]; j++)
				suf[i][j] = f[i][j];
		}
		else {
			for (int j = 0; j <= sz[x]; j++)
				for (int k = 0; k <= sz[i]; k++)
					(suf[i][j + k] += suf[e[x][p + 1]][j] * f[i][k]) %= mod;
		}
		sz[x] += sz[i];
	}
	
	//转移f(x,j): 
	for (int p = 0, lim; p < e[x].size(); p++) {
		int i = e[x][p];
		if (p == 0)	
			conv((p == 0 ? -1 : e[x][p - 1]), (p == e[x].size() - 1 ? -1 : e[x][p + 1]));
		if (p > 0) {
			int cnt2 = poly_div(lim, e[x][p]);
			poly_mul(lim - cnt2, e[x][p - 1]);
		}
		lim = (p == 0 ? 0 : psz[e[x][p - 1]]) + (p == e[x].size() - 1 ? 0 : ssz[e[x][p + 1]]);
		
		for (int j = 0; j <= d[i]; j++) {
			for (int k = 0; k <= lim; k++) {
				(f[x][j] += tmp[k] * f[i][j] % mod * j % mod * inv[j + k]) %= mod;
			}
		}
		
		for (int k = 0; k <= lim; k++) {
			S[i][k] = tmp[k];
//			tmp[k] = 0;	
		}
	}
	for (int i = sz[x] + 1; i >= 1; i--)
		f[x][i] = f[x][i - 1];
	f[x][0] = 0;
	sz[x]++;
	for (int i = 0; i <= sz[x]; i++)
		tmp[i] = 0;
}

void dfs(int x, int pr) {
	if (pr != 0) { //要变成O(n^2) 
		//计算(x,pr)为重边的概率
		int p, pre = -1, nxt = -1;
		for (p = 0; p < e[pr].size(); p++) 
			if (e[pr][p] == x) {
				pre = (p == 0 ? -1 : e[pr][p - 1]);
				nxt = (p == e[pr].size() - 1 ? -1 : e[pr][p + 1]);
				break;
			}
		//pfx[pre][]和suf[nxt][]卷起来，再和f[x][]做贡献 
		int lim = (pre == -1 ? 0 : psz[pre]) + (nxt == -1 ? 0 : ssz[nxt]); //这一步？是不是可以预先存好啊，对的 
		
		for (int i = 1; i <= d[x]; i++)
			for (int j = 0; j <= lim; j++)
				(val[x] += S[x][j] * f[x][i] % mod * i % mod * inv[i + j]) %= mod;
	}
	
	for (auto i: e[x])
		dfs(i, x);
}

ll sum = 0;
ll ans[N] = {};
void getans(int x, int pr) {
	if (x == 1)
		ans[x] = 0;
	else {
		ans[x] = (ans[pr] + 1 - val[x] + mod);
		if (ans[x] >= mod)
			ans[x] %= mod;
	}
	sum += ans[x];
	if (sum >= mod)
		sum%= mod;
	
	for (auto i: e[x])
		getans(i, x);
}

void CLEAR() {
	sum = 0;
	for (int i = 1; i <= n; i++) {
		vector<int>().swap(e[i]);
		val[i] = sz[i] = d[i] = ans[i] = 0;
	}
	for (int i = 1; i <= n; i++)
		for (int j = 0; j <= n; j++)
			f[i][j] = pfx[i][j] = suf[i][j] = tmp[j] = 0;
	
}
void slv() {
	CLEAR();
	cin >> n;
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		e[u].pb(v);
		e[v].pb(u);
	}
	srh(1, 0);
	dfs(1, 0);
	getans(1, 0);
	
	cout << sum << '\n';
}

signed main() {
//	freopen("1.in",	 "r", stdin);
//	freopen("1.out", "w", stdout) ;
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
//	int st = clock();
	fac[0] = ifac[0] = 1;
	for (int i = 1; i < N; i++) {
		fac[i] = fac[i - 1] * i % mod;
		ifac[i] = fpow(fac[i]);
		inv[i] = fac[i - 1] * ifac[i] % mod;
	}
	int subid, T = 1;
	cin >> subid >> T;
	while (T--)
		slv();
	return 0;
}
//100
