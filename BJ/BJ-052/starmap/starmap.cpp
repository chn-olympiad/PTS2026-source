#include "starmap.h"
#include<bits/stdc++.h>
#define pb push_back
#define popcnt __builtin_popcountll
#define bit bitset<M>

using namespace std;
typedef long long ll;
typedef vector<int> vint;
typedef pair<int, int> PII;

template<typename T> inline void checkmax(T &x, const T &y){if (x<y) x = y;}

template<typename T> inline void checkmin(T &x, const T &y){if (x>y) x = y;}

const int N = 505, M = 165;
int d[N], flag[N][N], id[N][N], ans[N], tot;
bit basis[M], from[M];

void init(int c, int t) {
    return;
}

inline void insert(bit x, int val){
	bit f;
	for (int i = M-1;i>=1;i--){
		if (!x[i]) continue;
		if (!basis[i][i]){
			tot++, f[tot] = 1, ans[tot] = val;
			basis[i] = x, from[i] = f; return;
		}
		x ^= basis[i], f ^= from[i];
	}
}

inline void Make(bit x){
	bit f;
	for (int i = M-1;i>=1;i--){
		if (!x[i]) continue;
		x ^= basis[i], f ^= from[i];
	}
	for (int i = 1;i<=tot;i++){
		if (f[i]){
			vint vec;
			for (int j = 1;j<=18;j++){
				if (ans[i]&(1<<j)) vec.pb(j);
			}
			invert(vec);
		}
	}
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
	memset(d, 0, sizeof(d));
	for (int i: u) d[i] ^= 1;
	for (int i: v) d[i] ^= 1;
	int f = n*(n-1)/2, s = 0;
	for (int i = 1;i<=n;i++) s += ((d[i]+n+1)&1);
	if (k%4 == 2) report(f);
	if (k%4 == 0) report(f-(f-m)%2);
	if (k%4 == 3){
		report(f-s/2); int x, y;
		if (k == 3){
			for (int i = 1;i<=n;i++) for (int j = i+1;j<=n;j++) flag[i][j] = 1;
			for (int i = 0;i<m;i++){
				x = u[i], y = v[i]; if (x>y) swap(x, y); flag[x][y] ^= 1;
			}
			x = 0;
			for (int i = 1;i<=n;i++){
				if (!((d[i]+n+1)&1)) continue;
				if (x) flag[x][i] ^= 1, x = 0;
				else x = i;
			}
			for (int i = 2;i<=n;i++){
				for (int j = i+1;j<=n;j++){
					if (flag[i][j]) invert({1, i, j});
				}
			}
			return;
		}
	}
	if (k%4 == 1){
		f -= s/2;
		if ((f-m)%2) f -= (s ? 1 : 3);
		report(f);
		f = n*(n-1)/2;
	}

	if (n<=18){
		for (int i = 1;i<M;i++) basis[i].reset(), from[i].reset();
		int e = tot = 0;
		for (int i = 1;i<=n;i++){
			for (int j = i+1;j<=n;j++) id[i][j] = id[j][i] = ++e;
		}
		bit x;
		for (int _ = 0, i;_<(1<<n);_++){
			if (popcnt(_)!=k) continue;
			i = _*2, x.reset();
			for (int j = 1;j<=n;j++){
				if (!(i&(1<<j))) continue;
				for (int k = j+1;k<=n;k++){
					if (!(i&(1<<k))) continue;
					x[id[j][k]] = 1;
				}
			}
			insert(x, i);
		}
		bit b;
		for (int i = 1;i<=e;i++) b[i] = 1;
		for (int i = 0;i<m;i++) b[id[u[i]][v[i]]].flip();
		if (k%4 == 0 && (f-m)%2) b[1].flip();
		if (k%2){
			int x, y, eu = 0, ev = 0, z;
			x = 0;
			for (int i = 1;i<=n;i++){
				if (!((d[i]+n+1)&1)) continue;
				if (x) b[id[x][i]].flip(), eu = x, ev = i, x = 0;
				else x = i;
			}
			if (k%4 == 1){
				f -= s/2;
				if ((f-m)%2){
					if (s){
						z = 1;
						if (z == eu || z == ev) z++;
						if (z == eu || z == ev) z++;
						b[id[eu][ev]].flip(), b[id[eu][z]].flip(), b[id[ev][z]].flip();
					}
					else{
						z = 1, eu= 2, ev = 3;
						b[id[eu][ev]].flip(), b[id[eu][z]].flip(), b[id[ev][z]].flip();
					}
				}
			}
		}
		Make(b);
		return;
	}
}