#include<bits/stdc++.h>
using namespace std; 
#define fer(i, a, b, args...) for(int i = (a), ##args; i <= (b); i++)
#define fel(i, a, b, args...) for(int i = (a), ##args; i >= (b); i--)
#define fcr(i, a, b, args...) for(int i = (a), ##args; i < (b); i++)
#define fcl(i, a, b, args...) for(int i = int(a) - 1, ##args; i >= (b); i--)
template <typename T> void chmax(T &x, T y) { if(y > x) x = y; }
template <typename T> void chmin(T &x, T y) { if(y < x) x = y; }
using LL = unsigned long long;
constexpr int N = 5e3 + 10; 
#define fi first
#define se second
#define epbk push_back
#define MOD 998244353
LL qpow(LL a, LL b) {
	LL ans = 1; 
	for(; b; b >>= 1) {
		if(b & 1) ans = ans * a % MOD; 
		a = a * a % MOD; 
	}
	return ans; 
}
LL inv(LL a) {
	return qpow(a, MOD - 2); 
}
LL numinv[N]; 
int n; 
vector<int> lbG[N]; 
LL f[N][N]; 

LL qz[N][N], hz[N][N], t[N]; 
int mxdep[N]; 
LL g[N][N]; 
int cnt; 
void ADD(LL &a, LL b) {
	a += b; 
	if(a > MOD) a -= MOD; 
}
void dfs(int x, int fa) {
	mxdep[x] = 1; 
	int soncnt = 0; 
	for(int const &to : lbG[x]) {
		if(to == fa) continue; 
		++soncnt; 
		dfs(to, x); 
		chmax(mxdep[x], mxdep[to] + 1); 
	}
	fer(i, 0, n) f[x][i] = g[x][i] = 0; 
	if(soncnt == 0) {
		f[x][1] = 1; 
		return; 
	}
	fer(i, 1, soncnt + 1) {
		fer(j, 0, n) {
			qz[i][j] = hz[i][j] = 0; 
		}
	}
	qz[0][0] = hz[soncnt + 1][0] = 1; 
	int i = 1; 
	int sum = 0; 
	for(int const &to : lbG[x]) {
		if(to == fa) continue; 
		fer(j, 1, mxdep[to]) {
			fer(k, j, sum + mxdep[to]) {
				ADD(qz[i][k], qz[i - 1][k - j] * f[to][j] % MOD); 
			}
		}
		sum += mxdep[to]; 
		i++; 
	}
	sum = 0; 
	fcl(ti, lbG[x].size(), 0) {
		if(lbG[x][ti] == fa) continue; 
		i--; 
		fer(j, 1, mxdep[lbG[x][ti]]) {
			fer(k, j, sum + mxdep[lbG[x][ti]]) {
				ADD(hz[i][k], hz[i + 1][k - j] * f[lbG[x][ti]][j] % MOD); 
			}
		}
		sum += mxdep[lbG[x][ti]]; 
	}
	int tsum = 0; 
	for(int const &to : lbG[x]) {
		if(to == fa) continue; 
		fer(i, 0, sum - mxdep[to]) t[i] = 0; 
		fer(j, 0, tsum) {
			fer(k, 0, sum - mxdep[to] - tsum) {
				ADD(t[j + k], qz[i - 1][j] * hz[i + 1][k] % MOD); 
			}
		}
		tsum += mxdep[to]; 
		LL tv; 
		fer(j, 2, mxdep[to] + 1) {
			tv = 0; 
			fer(k, 0, sum - mxdep[to]) {
				ADD(tv, (j - 1) * numinv[j - 1 + k] % MOD * f[to][j - 1] % MOD * t[k] % MOD); 
			}
			ADD(f[x][j], tv); 
			ADD(g[x][i], tv);
		}
		i++; 
	}
}
LL ans; 
void dfs2(int x, int fa, LL v) {
	(ans += v) %= MOD; 
	int i = 0; 
	for(int const &to : lbG[x]) {
		if(to == fa) continue; 
		dfs2(to, x, (v + (1 - g[x][++i] + MOD) % MOD) % MOD); 
	}
}
void work() {
	cin >> n; 
	fer(i, 1, n) lbG[i].clear(); 
	fer(i, 2, n, x, y) {
		cin >> x >> y; 
		lbG[x].epbk(y); 
		lbG[y].epbk(x); 
	}
	dfs(1, 0); 
	ans = 0; 
	dfs2(1, 0, 0); 
	cout << ans << endl; 
}
signed main() {
	// freopen("recollector7.in", "r", stdin); 
	freopen("recollector.in", "r", stdin); 
	freopen("recollector.out", "w", stdout); 
	ios::sync_with_stdio(0); 
	cin.tie(0); cout.tie(0); 
	fer(i, 1, 5000) numinv[i] = inv(i); 
	int taskid, T; 
	cin >> taskid >> T; 
	while(T--) {
		work(); 
	}
	return 0; 
}
/*

g++ recollector.cpp -o recollector -std=c++14 -O2 -static
./recollector

*/