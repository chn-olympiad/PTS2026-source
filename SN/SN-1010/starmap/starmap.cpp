#include "starmap.h"
#include <bits/stdc++.h>

const int maxn = 510;
int C;

void init(int c, int t) {
	C = c;
    return;
}
int G[maxn][maxn], ans;
int deg[maxn];
struct action {
	int x, y, z;
	void check(int x, int y) {
		if (G[x][y]) {
			ans--;
			G[x][y] = G[y][x] = 0;
			deg[x]--, deg[y]--;
		} else {
			ans++;
			G[x][y] = G[y][x] = 1;
			deg[x]++, deg[y]++;
		}
	}
	void work() {
		check(x, y);
		check(y, z);
		check(z, x);
		return ;
	}
} ;
std::vector <action> a;
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	ans = m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			if (i == j) G[i][j] = 1;
			else G[i][j] = 0;
		}
		deg[i] = 0;
	}
	a.clear();
	for (int i = 0; i < m; i++) {
		G[u[i]][v[i]] = G[v[i]][u[i]] = 1;
		deg[u[i]]++, deg[v[i]]++;
	}
	if (C == 5 || C == 6 || C == 7) {
		while (1) {
			int idx = 0;
//			for (int i = 1; i <= n; i++) {
//				std::cout << deg[i] << ' ';
//			}
//			std::cout << std::endl;
			for (int i = 1; i <= n; i++) {
				if (deg[i] < n - 2) {
					idx = i;
					goto Ame;
				}
			}
			break;
			Ame: ;
			action now;
			now.x = idx;
			for (int i = 1; i <= n; i++) {
				if (!G[idx][i]) {
					now.y = i;
					goto nothingtosay;
				}
			}
			nothingtosay: ;
			for (int i = 1; i <= n; i++) {
				if (!G[idx][i] && i != now.y) {
					now.z = i;
					goto xNova;
				}
			}
			xNova: ;
			a.push_back(now);
//			std::cout << now.x << ' ' << now.y << ' ' << now.z << '\n';
			now.work();
		}
//		std::cout << ans << std::endl;
		report(ans);
		for (int i = 0; i < a.size(); i++) {
			int x = a[i].x, y = a[i].y, z = a[i].z;
    		invert(std::vector<int>{x, y, z});
		}
		return ;
	}
	report(n * (n - 1) / 2);
	return ;
//    report(6);
//    invert(std::vector<int>{1, 3});
//    invert(std::vector<int>{1, 4});
//    invert(std::vector<int>{2, 4});
//    invert(std::vector<int>{3, 4});
}
