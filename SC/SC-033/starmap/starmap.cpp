#include "starmap.h"
#include <bits/stdc++.h>
#define fup(i, l, r) for (int i = (l); i <= (r); i++)
#define fdw(i, l, r) for (int i = (l); i >= (r); i--)
using lld = long long;
using llu = unsigned long long;

void init(int c, int t) {
	return;
}

const int N = 505;
int n, idx[N][N];
llu tot = 0, bs[N * N];
// llu ss[1<<28|5];
bool ins(llu s, llu t) {
	fdw(p, tot, 0) if (s >> p & 1) {
		if (!bs[p]) return bs[p] = s, true;
		s ^= bs[p];
	}
	return false;
}
std::vector<int> chs;
void DFS(int u, int k) {
	if (n - u + 1 < k) return;
	if (!k) {
		llu s = 0, t = 0;
		for (int x : chs) for (int y : chs) if (x < y) s |= (1llu << idx[x][y]);
		// for (int x : chs) t |= (1llu << (x - 1));
		// std::cout << std::bitset<28>(s) << "\n";
		ins(s, t);
		return ;
		// return ans += ins(s);
	}
	if (u > n) {
		assert(false);
		return;
	}
	DFS(u + 1, k);
	chs.push_back(u);
	DFS(u + 1, k - 1);
	chs.pop_back();
}
void starmap(int _n, int m, int k, int p, std::vector<int> U, std::vector<int> V) {
	n = _n;
	tot = 0;
	fup(i, 1, n - 1) fup(j, i + 1, n) idx[i][j] = tot++;
	// assert(tot == n * (n - 1) / 2);
	DFS(1, k);
	// fdw(i, tot - 1, 0) {
	// 	fup(j, i + 1, tot - 1)
	// 		if (bs[j] >> i & 1) bs[j] ^= bs[i];
	// }
	llu s = 0;
	fup(i, 0, m - 1) {
		int u = U[i], v = V[i];
		if (u > v) std::swap(u, v);
		s |= (1llu << idx[u][v]);
	}
	// puts("");
	// std::cout << std::bitset<28>(s) << "\n";
	// fup(i, 0, tot - 1)
	// 	std::cout << std::bitset<28>(bs[i]) << "\n";
	std::vector<llu> vc;
	fdw(i, tot - 1, 0) if (bs[i]) vc.push_back(bs[i]);
	int sz = vc.size();
	// printf("sz = %d\n", sz);
	int ans = 0;
	if (sz >= 26) {
		llu ss = s;
		fdw(i, tot - 1, 0) if ((~ss >> i & 1) && bs[i]) {
			ss ^= bs[i];
		}
		ans = (int)__builtin_popcountll(ss);
	}else {
		fup(t, 0, (1 << sz) - 1) {
			// int p = std::__lg(t & -t);
			// ss[t] = ss[t & (t - 1)] ^ vc[p];
			llu ss = s;
			fdw(i, sz - 1, 0) if (t >> i & 1) {
				ss ^= vc[i];
			}
			// if ((int)__builtin_popcountll(ss) == 13) std::cout << std::bitset<28>(t) << "\n";
			ans = std::max(ans, (int)__builtin_popcountll(ss));
		}
	}
	report(ans);
}
