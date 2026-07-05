#include<bits/stdc++.h>
#include "starmap.h"
#define fi first
#define se second
#define pb push_back
#define pii pair<int, int>
#define ll long long
using namespace std;

int C;
void init(int c, int t){C = c;}
const int maxm = 1e5 + 5;
const int maxn = 505;
int a[maxn][maxn], id[maxn][maxn], tot, b[maxn][maxn], p[maxm], Ans[maxm], tt[maxm];
vector<int> tmp[maxm];
mt19937 rnd(time(0));
pii idx[maxm];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
	#define upd(u, v) a[u][v] = (a[v][u] ^= 1)
	if(C <= 4){
		tot = 0;
		for(int i = 1; i <= n; i++) for(int j = 1; j <= n; j++) a[i][j] = 0;
		for(int i = 1; i <= n; i++) for(int j = i + 1; j <= n; j++){
			id[i][j] = id[j][i] = ++tot;
			idx[tot] = {i, j};
		}
		for(int i = 0; i < m; i++){
			a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
		}
		if(k == 2){
			report(1ll * n * (n + 1) / 2);
			for(int i = 1; i <= n; i++) for(int j = i + 1; j <= n; j++) if(!a[i][j]) invert(vector<int>({i, j}));
			return ;
		}
		int c = 0;
		for(int i = 0; i < 1 << n; i++) if(__builtin_popcount(i) == k){
			c++;
			::p[c] = i;
			vector<int>().swap(tmp[c]);
			for(int j = 0; j < n; j++) if(i >> j & 1) for(int k = j + 1; k < n; k++) if(i >> k & 1){
				tmp[c].pb(id[j + 1][k + 1]);
			}
		}
		for(int i = 1; i <= n; i++) for(int j = 1; j <= n; j++) b[i][j] = a[i][j];
		int T = 2000, mx = 0;
		while(T--){
		for(int i = 1; i <= n; i++) for(int j = 1; j <= n; j++) a[i][j] = b[i][j];
			for(int i = 1; i <= c; i++){
				tt[i] = rnd() % 2;
				if(tt[i]){
					for(int j : tmp[i]) upd(idx[i].fi, idx[i].se);
				}
			}
			int ans = 0; for(int i = 1; i <= n; i++) for(int j = i + 1; j <= n; j++) ans += a[i][j];
			if(ans > mx){
				mx = ans;
				for(int i = 1; i <= c; i++) Ans[i] = tt[i];
			}
		}
		report(mx);
		for(int i = 1; i <= c; i++){
			int x = ::p[c];
			vector<int> y; for(int j = 0; j < n; j++) if(x >> j & 1) y.pb(j + 1);
			invert(y);
		}
		return ;
	}
	if(5 <= C && C <= 7){
		vector<vector<int>> t;
		for(int i = 1; i <= n; i++) for(int j = 1; j <= n; j++) a[i][j] = 0;
		for(int i = 0; i < m; i++) upd(u[i], v[i]);
		for(int i = 1; i < n; i++){
			for(int j = i + 1; j < n; j++){
				if(!a[i][j]){
					upd(i, j);
					upd(i, n);
					upd(j, n);
					t.pb(vector<int>({i, j, n}));
				}
			}
		}
		vector<int> tmp;
		for(int i = 1; i < n; i++){
			if(!a[n][i]) tmp.pb(i);
		}
		while(tmp.size() >= 2){
			int x = tmp.back(); tmp.pop_back();
			int y = tmp.back(); tmp.pop_back();
			upd(x, y);
			upd(x, n);
			upd(y, n); 
			t.pb(vector<int>({x, y, n}));
		}
		int ans = 0; for(int i = 1; i <= n; i++) for(int j = i + 1; j <= n; j++) ans += a[i][j];
		report(ans);
		for(auto x : t){
			invert(x);
		}
	}
}
