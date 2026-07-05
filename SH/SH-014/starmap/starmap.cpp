#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

int id;

void init(int c, int t) {
	id = c;
    return;
}

struct Node {
	int x, y, z;
} a[1000100];

int tot;
int deg[1100];
bool d[510][510];

inline void upd(int x) {
	d[a[x].x][a[x].y] ^= 1;
	d[a[x].y][a[x].x] ^= 1;
	d[a[x].x][a[x].z] ^= 1;
	d[a[x].z][a[x].x] ^= 1;
	d[a[x].y][a[x].z] ^= 1;
	d[a[x].z][a[x].y] ^= 1;
	return;
}

inline void upd2(int x, int y, int z) {
	d[x][y] ^= 1;
	d[y][x] ^= 1;
	d[x][z] ^= 1;
	d[z][x] ^= 1;
	d[y][z] ^= 1;
	d[z][y] ^= 1;
	return;
}

int N;
bool vis[510];

inline int calc() {
	int ss = 0;
	for (int i = 1; i <= N; i++) {
		for (int j = i + 1; j <= N; j++) {
			ss += d[i][j];
		}
	}
	return ss;
}

int tl;
int tmp[1000100];

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	N = n;
	if (k == 3) {
		tot = 0;
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				d[i][j] = 0;
			}
		}
		for (int i = 1; i <= n; i++) {
			vis[i] = 0;
			if ((n - 1) & 1) {
				deg[i] = 1;
			} else {
				deg[i] = 0;
			}
		}
		for (int i = 0; i < m; i++) {
			d[u[i]][v[i]] = d[v[i]][u[i]] = 1;
			deg[u[i]] ^= 1;
			deg[v[i]] ^= 1;
		}
		for (int i = 1; i <= n; i++) {
			int x = 0;
			for (int j = 1; j <= n; j++) {
				if (!vis[j]) {
					if (!deg[j]) {
						x = j;
						break;
					}
					x = j;
				}
			}
			vis[x] = 1;
			int s1 = -1;
			for (int j = 1; j <= n; j++) {
				if (j == x) {
					continue;
				}
				if (!d[x][j]) {
					if (s1 == -1) {
						s1 = j;
					} else {
						tot++;
						a[tot].x = x;
						a[tot].y = s1;
						a[tot].z = j;
						upd(tot);
						s1 = -1;
					}
				}
			}
		}
		int ss = calc();
		report(ss);
		for (int i = 1; i <= tot; i++) {
			//~ cout << a[i].x << " " << a[i].y << " " << a[i].z << endl;
			invert(vector<int>{a[i].x, a[i].y, a[i].z});
		}
		return;
	}
	//~ if (n <= 18) {
		//~ tot = 0;
		//~ for (int i = 1; i <= n; i++) {
			//~ for (int j = 1; j <= n; j++) {
				//~ d[i][j] = 0;
			//~ }
		//~ }
		//~ for (int i = 0; i < m; i++) {
			//~ d[u[i]][v[i]] = 1;
			//~ d[v[i]][u[i]] = 1;
		//~ }
		//~ for (int i = 0; i < (1 << n); i++) {
			//~ if (__builtin_popcount(i) == k) {
				//~ tl++;
				//~ tmp[++tl] = i;
			//~ }
		//~ }
		//~ return;
	//~ }
	for (int i = 1; i <= n; i++) {
		deg[i] = 0;
	}
	for (int i = 0; i < m; i++) {
		deg[u[i]] ^= 1;
		deg[v[i]] ^= 1;
	}
	int ans = 0;
	//~ int ans = n * (n - 1) / 2;
	if (k & 1) {
		for (int i = 1; i <= n; i++) {
			if (((n - 1) ^ deg[i]) & 1) {
				ans--;
			}
		}
		//~ cout << "@@" << ans << endl;
		ans /= 2;
		ans += n * (n - 1) / 2;
		int xx = k * (k - 1) / 2;
		if (!(xx & 1)) {
			if ((ans - m) & 1) {
				if (ans == n * (n - 1) / 2) {
					if (k >= 9) {
						ans -= 2;
					}
				}
				ans--;
			}
		}
	} else {
		int xx = k * (k - 1) / 2;
		if (!(xx & 1)) {
			if ((n * (n - 1) / 2 - m) & 1) {
				ans--;
			}
		}
		ans += n * (n - 1) / 2;
	}
	//~ if (ans == 124749) {
		//~ cout << n << " " << m << " " << k << endl;
	//~ }
	//~ if (ans == 2414) {
		//~ cout << n << " " << m << " " << k << endl;
	//~ }
	//~ if (ans == 152) {
		//~ cout << "!!" << n << " " << m << " " << k << endl;
	//~ }
	report(ans);
	return;
    //~ report(6);
    //~ invert(std::vector<int>{1, 3});
    //~ invert(std::vector<int>{1, 4});
    //~ invert(std::vector<int>{2, 4});
    //~ invert(std::vector<int>{3, 4});
}
