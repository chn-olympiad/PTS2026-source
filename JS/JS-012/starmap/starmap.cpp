// Fairy Tale.

#include "starmap.h"
#include <bits/stdc++.h>
using std::cin; using std::cout;
using std::cerr; using std::endl;
using std::min; using std::max;
using std::vector; using std::sort;

using u32 = uint32_t;
using u64 = uint64_t;

void init(int c, int t) {}
void report(int c);
void invert(vector<int> s);

#define MAXN 505
int cg[MAXN][MAXN], deg[MAXN];

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	if ((k & 1) == 1) {
		for (int i = 1; i <= n; ++i) 
			for (int j = 1; j <= n; ++j) 
				cg[i][j] = (i != j);
		for (int i = 1; i <= n; ++i) deg[i] = ((n ^ 1) & 1);
		for (int j = 0; j < m; ++j) 
			cg[u[j]][v[j]] = cg[v[j]][u[j]] = 0, deg[u[j]] ^= 1, deg[v[j]] ^= 1;
		int rev_time = 0;
		vector<vector<int>> inv_vec;
		auto invert_3 = [&](int x, int y, int z) -> void {
			++rev_time, inv_vec.push_back(vector<int>({x, y, z}));
			for (int u : {x, y, z}) for (int v : {x, y, z}) cg[u][v] ^= 1;
		};
		for (int i = 1; i <= n; ++i) {
			int lst = -1;
			for (int j = 1; j <= n; ++j) if (j != i && cg[i][j] == 1) {
				if (lst == -1) lst = j; else invert_3(i, lst, j), lst = -1;
			}
		}
		int ans = n * (n - 1) / 2 - std::accumulate(deg + 1, deg + n + 1, 0) / 2;
		if (k > 3 && (rev_time & 1) && !((k * (k - 1) / 2) & 1)) {
			if (*std::max_element(deg + 1, deg + n + 1) == 1) ans -= 1;
			else ans -= 3;
		}
		report(ans);
		if (k == 3) for (auto vec : inv_vec) invert(vec);
		return;
	}
	int lim = n * (n - 1) / 2;
	if ((m & 1) != (lim & 1) && !((k * (k - 1) / 2) & 1)) lim -= 1;
	report(lim);
}
