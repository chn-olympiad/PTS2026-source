// GZ-026 贵阳市云城中学 王乾隆 
#include "starmap.h"
#include <bits/stdc++.h>
#define X first
#define Y second
#define rep(i, a, b) for (int i = (a); i <= (b); i++)
#define per(i, a, b) for (int i = (a); i >= (b); i--)
#define mp make_pair
#define pb push_back
using namespace std;
typedef long long int ll;
using pii = pair<int, int>;
constexpr int maxn = 2e5 + 10, mod = 998244353;
// QWQ
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
首先相同的选择不会进行多次
暴力怎么写，首先这玩意是异或线性基 
*/ 
using vec = vector<int>;
int g[505][505], Cid;
void init(int c, int t) {
	Cid = c;
    return;
}
vec ans[maxn];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	rep(i, 0, m - 1) g[u[i]][v[i]] = g[v[i]][u[i]] = 1; 
	rep(i, 1, p) ans[i].clear();
	if (1 <= Cid && Cid <= 4) report(n * (n - 1) / 2);
	else {
		int ct = 0, W = 0;
		rep(i, 1, n) {
			rep(j, i + 1, n) {
				rep(k, j + 1, n) {
					if (!g[i][j] && !g[j][k] && !g[k][i]) {
						g[i][j] = g[j][i] = g[j][k] = g[k][j] = g[k][i] = g[i][k] = 1;
						ans[++ct] = { i, j, k };
						if (ct == p) {
							// cout << "wtf:" << W << "\n";
							rep(i, 1, n) rep(j, i + 1, n) W += g[i][j];
							report(W);
							rep(i, 1, ct) invert(ans[i]);
							return;
						}
					}
				}
			}
		}
		rep(i, 1, n) rep(j, 1, n) rep(k, 1, n) {
			if (i != j && j != k && i != k) {
				if (g[i][j] + g[j][k] + g[i][k] < 2) {
					int k = g[i][j] + g[j][k] + g[i][k];
					g[i][j] ^= 1, g[j][i] ^= 1, g[j][k] ^= 1, g[k][j] ^= 1, g[k][i] ^= 1, g[i][k] ^= 1;
					ans[++ct] = { i, j, k };
					if (ct == p) {
						// cout << "wtf:" << W << "\n";
						rep(i, 1, n) rep(j, i + 1, n) W += g[i][j];
						report(W);
						rep(i, 1, ct) invert(ans[i]);
						return;
					}
				}
			}
		} 
		rep(i, 1, n) rep(j, i + 1, n) W += g[i][j];
		// cout << "wtf:" << W << " " << ct << "\n";
		report(W);
		rep(i, 1, ct) invert(ans[i]);
		return;
	}
	return;
}

// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
/*
int main() {
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout); 
	
	return 0;
}
*/

