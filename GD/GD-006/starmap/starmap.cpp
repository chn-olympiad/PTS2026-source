#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
typedef long long ll;
const int N = 505;
int n, k, lim, ans, dg[N], sk[N], tp;
bool e[N][N], ins[N];
void init(int c, int t){}
void starmap(int _n, int m, int _k, int _lim, vector<int> _u, vector<int> _v){
	memset(e, 0, sizeof(e)), n = _n, k = _k, lim = _lim;
	for (int i = 1;i <= n;i ++)
	for (int j = 1;j <= n;j ++) if (i != j) e[i][j] = 1;
	for (int i = 0;i < m;i ++) e[_u[i]][_v[i]] = e[_v[i]][_u[i]] = 0;
	ans = n * n - n >> 1, memset(dg, 0, sizeof(dg));
	for (int i = 1;i <= n;i ++)
	for (int j = 1;j <= n;j ++) dg[i] += e[i][j];
	if (k & 1){
		for (int i = 1, j = 0;i <= n;i ++){
			if (dg[i] & 1){
				if (j) e[i][j] ^= 1, e[j][i] ^= 1, j = 0;
				else j = i, ans --;
			}
		}
	}
	if ((k * k - k >> 1 & 1 ^ 1) && (ans - m & 1)){
		if (k % 2 && ans == n * n - n >> 1) ans -= 2;
		ans --;
	}report(ans);
	if (k == 3){

	}
	else {
		
	}
}
