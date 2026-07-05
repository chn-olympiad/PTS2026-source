#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 205;
bitset <N> f[N], c[N];
int id[N], cnt, e[505][505], cid[N], dp[170][262144], tst[N], ud[N], deg[505];
bool ts[170][262144];
bitset <262144> vs;
void ins(bitset <N> t, int d){
	bitset <N> h;
	for(int i = N - 1; i >= 0; i--) if(t[i]){
		if(f[i][i]) h ^= c[i], t ^= f[i];
		else{
			f[i] = t, c[i] = h;
			c[i][cnt] = 1, id[cnt++] = d;
			return ;
		}
	}
}
void dfs(int x, int y){
	if(!x) return ;
	if(ts[x][y]){
		dfs(x - 1, y ^ tst[x]);
		for(int i = 0; i < N; i++) if(c[ud[x]][i]) vs.flip(id[i]);
	} else dfs(x - 1, y);
}
void init(int c, int t){ ;}
void starmap(int n, int m, int k, int p, vector <int> u, vector <int> v){
	if(n <= 18){
		cnt = 0, vs.reset();
		for(int i = 0; i < N; i++) f[i].reset(), c[i].reset(), cid[i] = id[i] = tst[i] = ud[i] = 0;
		memset(e, 0, sizeof e), memset(ts, 0, sizeof ts);
		for(int i = 0; i < m; i++) e[u[i] - 1][v[i] - 1] = 1;
		int h = n * (n - 1) / 2;
		for(int i = 1; i < (1 << n); i++) if(__builtin_popcount(i) == k){
			bitset <N> t;
			for(int j = 0; j < n; j++) if(i >> j & 1)
				for(int k = j + 1; k < n; k++) if(i >> k & 1) t[(k - 1) * k / 2 + j] = 1;
			ins(t, i);
		}
		for(int i = 0; i < h; i++) if(f[i][i])
			for(int j = i + 1; j < h; j++) if(f[j][i]) f[j] ^= f[i], c[j] ^= c[i];
		int st = 0, tc = 0;
		for(int i = 0; i < h; i++) if(!f[i][i]) cid[i] = ++tc;
		for(int i = 0; i < n; i++)
			for(int j = i + 1; j < n; j++){
				int id = (j - 1) * j / 2 + i;
				if(e[i][j] && !f[id][id]) st |= 1 << cid[id] - 1;
			}
		memset(dp, ~0x3f, sizeof dp);
		dp[0][st] = 0; int ls = 0;
		for(int j = 1; j < n; j++) for(int i = 0; i < j; i++){
			int id = (j - 1) * j / 2 + i;
			if(f[id][id]){
				ls++;
				ud[ls] = id;
				for(int k = 0; k < h; k++) if(!f[k][k] && f[id][k]) tst[ls] |= 1 << cid[k] - 1;
				for(int k = 0; k < (1 << tc); k++){
					if(dp[ls][k] < dp[ls - 1][k] + e[i][j]) dp[ls][k] = dp[ls - 1][k] + e[i][j], ts[ls][k] = 0;
					if(dp[ls][k ^ tst[ls]] < dp[ls - 1][k] + !e[i][j]) dp[ls][k ^ tst[ls]] = dp[ls - 1][k] + !e[i][j], ts[ls][k ^ tst[ls]] = 1;
				}
			}
		}
		int ans = 0;
		for(int k = 0; k < (1 << tc); k++) ans = max(ans, dp[ls][k] + __builtin_popcount(k));
		report(ans);
		for(int k = 0; k < (1 << tc); k++) if(dp[ls][k] + __builtin_popcount(k) == ans){ dfs(ls, k); break;}
		for(int k = 0; k < (1 << n); k++) if(vs[k]){
			vector <int> y;
			for(int j = 0; j < n; j++) if(k >> j & 1) y.push_back(j + 1);
			invert(y);
		}
		return ;
	}
	memset(e, 0, sizeof e); 
	memset(deg, 0, sizeof deg); 
	for(int i = 0; i < m; i++) e[u[i]][v[i]] = e[v[i]][u[i]] = 1, deg[u[i]]++, deg[v[i]]++;
	if(k == 3){
		int ans = 0;
		for(int i = 1; i <= n; i++) ans += ((n & 1) == (deg[i] & 1));
		report(n * (n - 1) / 2 - ans / 2);
		while(1){
			int t = 0;
			for(int i = 1; i <= n; i++) if(deg[i] <= n - 3){
				int cx = 0; t = 1;
				for(int j = 1; j <= n; j++) if(i != j){
					if(!cx && !e[i][j]) cx = j;
					else if(!e[i][j]){
						deg[i] += 2;
						if(!e[j][cx]) deg[j] += 2, deg[cx] += 2;
						e[i][j] ^= 1, e[i][cx] ^= 1, e[j][cx] ^= 1; 
						e[j][i] ^= 1, e[cx][i] ^= 1, e[cx][j] ^= 1;
						invert({i, j, cx});
						break;
					}
				}
				break;
			}
			if(!t) break;
		}
		return ;
	}
	if(k % 2 == 0) return report(n * (n - 1) / 2 - (k % 4 == 0 && ((n * (n - 1) / 2 & 1) != (m & 1))));
	int ans = 0;
	for(int i = 1; i <= n; i++) ans += ((n & 1) == (deg[i] & 1));
	report(n * (n - 1) / 2 - ans / 2);
}
//int main(){
//	freopen("starmap8.in", "r", stdin);
//	cin >> n >> k;
//	int sum = 0;
//	for(int i = 0; i < n * (n - 1) / 2; i++) if(!f[i][i]) sum++, cout << i << '\n';
//	for(int i = 0; i < n * (n - 1) / 2; i++) if(f[i][i]){
//		for(int j = 0; j < n * (n - 1) / 2; j++) if(!f[j][j]) cout << f[i][j]; cout << '\n';
//		cout << i << '\n';
//		for(int j = 0; j < cnt; j++) if(c[i][j]){
//			for(int k = 0; k < n; k++) if(id[j] >> k & 1) cout << k << ' ';
//			cout << '\n';
//		}
//		cout << '\n';
//	}
//	cout << sum;
//	cin >> c >> T;
//	while(T--){
//		cin >> n >> m >> k >> p;
//		memset(deg, 0, sizeof deg);
//		int sum = 0;
//		for(int i = 1, u, v; i <= m; i++) cin >> u >> v, deg[u] ^= 1, deg[v] ^= 1;
//		for(int i = 1; i <= n; i++) sum += (deg[i] & 1) == (n & 1);
//		if(k % 2 == 0) cout << 0 << ' ' << n * (n - 1) / 2 - (k % 4 == 0 && ((m & 1) != (n * (n - 1) / 2 & 1))) << '\n';
//		else cout << "1 " << n * (n - 1) / 2 - sum / 2 << ' ' << n * (n - 1) / 2 << '\n';
//	}
//	return 0;
//}

