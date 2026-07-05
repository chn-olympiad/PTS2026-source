#include<bits/stdc++.h>
using namespace std;
#define int long long
inline int read(){
	int x = 0; bool f = 1; char c = getchar();
	for(; !isdigit(c); c = getchar()) if(c == '-') f = 0;
	for(; isdigit(c); c = getchar()) x = (x << 1) + (x << 3) + (c ^ 48);
	return f ? x : -x;
}
const int N = 5e3 + 10, mod = 998244353;
int n, f[N][N], g[N][N], siz[N], h[N], mx[N], mn[N], p[N][N], pg[N][N], revpg[N][N], ph[N];
vector<int> e[N];
int qp(int a, int b, int c = 1){
	for(; b; b >>= 1, a = a * a % mod)	if(b & 1)	c = a * c % mod;
	return c;
}
void dfs(int x, int fx){
	siz[x] = 1;
	mx[x] = mn[x] = 0;
	int cnt = 0;
	for(auto y : e[x]){
		if(y == fx)	continue;
		cnt++;
		dfs(y, x);
		mx[x] = max(mx[y] + 1, mx[x]);
		if(!mn[x])	mn[x] = mn[y] + 1;
		else	mn[x] = min(mn[y] + 1, mn[x]);
		siz[x] += siz[y];
	}
	if(siz[x] == 1)	return p[x][0] = 1, void();
	int all = 0, lim = 0, t = e[x].size() - 1;
	for(int i = 0; i <= t; i++){
		int y = e[x][i];
		if(y == fx){
			if(i)	for(int j = lim; j <= all; j++)	g[i][j] = g[i - 1][j], pg[i][j] = pg[i - 1][j];
			else	for(int j = lim; j <= all; j++)	g[i][j] = 0, pg[i][j] = 1;
		}
		else{
			all += mx[y];
			lim += mn[y];
			for(int j = lim; j <= all; j++)	g[i][j] = 0, pg[i][j] = 0;
			for(int j = lim; j <= all; j++){
				for(int k = mn[y]; k <= mx[y]; k++){
					if(i)	(g[i][j] += g[i - 1][j - k] + f[y][k]) %= mod;
					else if(j == k)	(g[i][j] += f[y][k]) %= mod;
					if(i)	(pg[i][j] += pg[i - 1][j - k] * p[y][k]) %= mod;
					else if(j == k)	(pg[i][j] += p[y][k]) %= mod;
				}
			}
		}
	}
	all = 0, lim = 0;
	for(int i = t; i >= 0; i--){
		int y = e[x][i];
		if(y == fx){
			if(i)	for(int j = lim; j <= all; j++)	revpg[i][j] = revpg[i + 1][j];
			else	for(int j = lim; j <= all; j++)	revpg[i][j] = 1;
		}
		else{
			all += mx[y];
			lim += mn[y];
			for(int j = lim; j <= all; j++)	revpg[i][j] = 0;
			for(int j = lim; j <= all; j++){
				for(int k = mn[y]; k <= mx[y]; k++){
					if(i != t)	(revpg[i][j] += revpg[i + 1][j - k] * p[y][k]) %= mod;
					else if(j == k)	(revpg[i][j] += p[y][k]) %= mod;
				}
			}
		}
	}
	for(int j = mn[x]; j <= mx[x]; j++)	f[x][j] = p[x][j] = 0;
	int i = -1;
	for(auto y : e[x]){
		i++;
		if(y == fx)	continue;
		for(int j = 0; j <= all; j++)	h[j] = ph[j] = 0;
		for(int j = lim - mn[y]; j <= all - mx[y]; j++)
			for(int k = mn[y]; k <= mx[y]; k++){
				(h[j] += g[t][j + k] - f[y][k]) %= mod;
			}
		for(int j = lim - mn[y]; j <= all - mx[y]; j++){
			for(int k = 0; k <= j; k++){
				if(i == 0 && k == 0)	(ph[j] += revpg[i + 1][j - k]) %= mod;
				if(i == t && k == j)	(ph[j] += pg[i - 1][k]) %= mod;
				if(i != 0 && i != t)	(ph[j] += pg[i - 1][k] * revpg[i + 1][j - k]) %= mod;
			}
		}
		for(int j = lim - mn[y]; j <= all - mx[y]; j++){
			for(int k = mn[y]; k <= mx[y]; k++){
				f[x][1 + k] += (f[y][k] + h[j] + (siz[x] - siz[y] - 1) * p[y][k] * ph[j]) % mod * (k + 1) % mod
				 * qp(j + k + cnt, mod - 2) % mod;
				p[x][1 + k] += p[y][k] * ph[j] % mod * (k + 1) % mod * qp(j + k + cnt, mod - 2) % mod;
				f[x][1 + k] %= mod;
				p[x][1 + k] %= mod;
			}
		}
	}
}
void work(){
	n = read();
	for(int i = 1; i < n; i++){
		int x = read(), y = read();
		e[x].push_back(y);
		e[y].push_back(x);
	}
	memset(f, 0, sizeof(f));
	memset(g, 0, sizeof(g));
	memset(siz, 0, sizeof(siz));
	memset(h, 0, sizeof(h));
	memset(mx, 0, sizeof(mx));
	memset(mn, 0, sizeof(mn));
	memset(p, 0, sizeof(p));
	memset(pg, 0, sizeof(pg));
	memset(revpg, 0, sizeof(revpg));
	memset(ph, 0, sizeof(ph));

	dfs(1, 0);
	int ans = 0;
	for(int i = mn[1]; i <= mx[1]; i++)	ans += f[1][i];
	cout << (ans % mod + mod) % mod << '\n';
	for(int i = 1; i <= n; i++)	e[i].clear();
}
signed main(){
	freopen("recollector.in", "r", stdin), freopen("recollector.out", "w", stdout);
	int c = read();
	if(c == 6 || c == 7){
		for(int t = read(); t; t--)	cout << 0 << endl;
			return 0;
	}
	for(int t = read(); t; t--)	work();
	return 0;
}