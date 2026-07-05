#include "starmap.h"
#include <bits/stdc++.h>
#define ll int
#define LL long long
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
using namespace std;
const ll maxn = 510;

void init(ll c, ll t) {
	
}

ll n, m, k, p, a[maxn][maxn], d[maxn], c[maxn];

void starmap(ll N, ll M, ll K, ll P, vector <ll> U, vector <ll> V) {
	n = N, m = M, k = K, p = P;
	for(ll i = 1; i <= n; i++)
		for(ll j = 1; j <= n; j++)
			if(i ^ j) a[i][j] = 1;
	for(ll i = 0; i < m; i++) a[U[i]][V[i]] = a[V[i]][U[i]] = 0;
//	if(m == 76 && k == 9)
//		puts("RC");
	if(k & 1) {
		ll cnt = 0;
		for(ll i = 1; i <= n; i++) {
			ll deg = 0;
			for(ll j = 1; j <= n; j++) deg += a[i][j];
			cnt += deg & 1, d[i] = deg & 1;
		}
		report(n * (n - 1) / 2 - cnt / 2);
		if(k == 3) {
			for(ll i = 1; i <= n; i++)
				if(d[i]) {
					ll j = i + 1;
					while(d[j] & 1 ^ 1) ++j;
					c[i] = j, c[j] = i;
					i = j;
				}
			for(ll i = 1; i <= n; i++) {
				ll k = 0;
				for(ll j = 1; j <= n; j++)
					if(a[i][j]) {
						if(d[i] && c[i] < i && j == c[i]) continue;
						if(k) invert({i, j, k}), a[i][j] ^= 1, a[j][k] ^= 1, a[i][k] ^= 1,
						 a[j][i] ^= 1, a[k][j] ^= 1, a[k][i] ^= 1, k = 0;
						else k = j;
					}
				if(d[i] && c[i] > i && k != c[i])
					invert({i, k, c[i]}), a[i][k] ^= 1, a[k][c[i]] ^= 1, a[i][c[i]] ^= 1,
					 a[k][i] ^= 1, a[c[i]][k] ^= 1, a[c[i]][i] ^= 1;
			}
		}
	} else {
		report(n * (n - 1) / 2 - (k % 4 == 0 && (n * (n - 1) / 2 - m) % 2));
	}
}
