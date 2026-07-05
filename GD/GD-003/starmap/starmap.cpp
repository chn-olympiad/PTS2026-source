#include <bits/stdc++.h>
#include "starmap.h"
#define _rep(i,a,b) for(int i = a; i <= b; ++i)
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
using namespace std;
using ll = long long; using pii = pair<int,int>;
int in(void) { int x; scanf("%d", &x); return x; }
const int kN = 505;
int C;
void init(int c, int t) {
	C = c;
}

int G[10][10], id;
int bas[30], U[30], ID[30]; 
bitset<256> trac[30];
void insert(int x, bitset<256> T) {
	for(int i = id - 1; ~i; --i) if(x >> i & 1) {
		if(!bas[i]) { bas[i] = x, trac[i] = T; break; }
		x ^= bas[i], T ^= trac[i];
	}
}
void starmap(int n, int m, int k, int _, vector<int> u, vector<int> v) {
	if(C <= 2) {
		id = 0; 
		_rep(i,0,n - 1) _rep(j,i + 1,n - 1) G[i][j] = id++;
		_rep(i,0,id - 1) bas[i] = 0, trac[i].reset();
		_rep(i,0,(1 << n) - 1) if(__builtin_popcount(i) == k) {
			int f = 0; bitset<256> T; T[i] = 1; 
			_rep(j,0,n - 1) if(i >> j & 1) _rep(k,j + 1,n - 1) if(i >> k & 1) f |= 1 << G[j][k];
			insert(f, T);
		}
		int r = 0; _rep(i,0,m - 1) --u[i], --v[i], r |= 1 << G[u[i]][v[i]];
		int ans = 0, ai = m, N = 0;
		_rep(i,0,id - 1) if(bas[i]) U[N] = bas[i], ID[N] = i, ++N; 
		_rep(i,1,N - 1) U[i] ^= U[i - 1];
		_rep(i,1,(1 << N) - 1) {
			r ^= U[__lg(i & -i)];
			int t = __builtin_popcount(r); if(t > ai) {
				ai = t, ans = i;
				if(ai == id) break;
			}
		}
 		report(ai);
		_rep(j,0,N - 1) if(ans >> j & 1) {
			_rep(i,0,(1 << n) - 1) if(trac[ID[j]][i]) {
				vector<int> z; z.reserve(k);
				_rep(_,0,n - 1) if(i >> _ & 1) z.push_back(_ + 1);
				invert(z);
			}
		}
		return;
	}
	if((5 <= C && C <= 7) || k == 3) {
		static bitset<kN> G[kN];
		_rep(i,1,n) G[i].reset();
		_rep(i,1,n) _rep(j,1,n) if(i != j) G[i][j] = 1;
		_rep(i,0,m - 1) G[u[i]][v[i]] = G[v[i]][u[i]] = 0;
		vector<vector<int>> ans;
		while(1) {
			_rep(i,1,n) while(G[i].count() > 1) {
				int u = G[i]._Find_first(); G[i][u] = G[u][i] = 0;
				int v = G[i]._Find_next(u); G[i][v] = G[v][i] = 0;
				G[u][v].flip(), G[v][u].flip();
				// debug("Flip %d %d %d\n", i, u, v);
				// debug("G[4][5] = %d\n", int(G[4][5]));
				assert(i != u && u != v && i != v);
				ans.push_back(vector<int>({i, u, v}));
			}
			bool flg = 0;
			_rep(i,1,n) if(G[i].count() > 1) { flg = 1; break; }
			if(!flg) break; 
		}
		int cnt = n * (n - 1);
		// _rep(i,1,n) _rep(j,1,n) debug("%d%c", int(G[i][j]), " \n"[j == n]);
		_rep(i,1,n) cnt -= G[i].count();
		report(cnt /= 2);
		for(auto &u : ans) invert(u);
		return;
	}
}