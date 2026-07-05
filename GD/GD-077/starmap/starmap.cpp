#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
namespace my_code{
	const int mxn = 505;
	int Sub, n, m, k, lim, deg[mxn];
	bool e[mxn][mxn];
	void init(int Sub0){
		Sub = Sub0;
	}
	namespace Sub1{
		void solve(){
			int i, t = 0;
			for(i = 1; i <= n; i++){
				if((deg[i] ^ n - 1) & 1) t++;
			}
			report((n * (n - 1) >> 1) - (t >> 1));
		}
	}
	void starmap(int n0, int m0, int k0, int lim0, vector<int> U0, vector<int> V0){
		n = n0; m = m0; k = k0; lim = lim0;
		int i, j, u, v;
		for(i = 1; i <= n; i++){
			deg[i] = 0;
			for(j = 1; j <= n; j++){
				e[i][j] = false;
			}
		}
		for(i = 0; i < m; i++){
			u = U0[i] + 1; v = V0[i] + 1;
			deg[u]++; deg[v]++;
			e[u][v] = e[v][u] = true;
		}
		if(k == 3){
			Sub1::solve(); return;
		}
	}
}
void init(int Sub, int t){
	my_code::init(Sub);
}
void starmap(int n, int m, int k, int lim, vector<int> U, vector<int> V){
	my_code::starmap(n, m, k, lim, U, V);
}
