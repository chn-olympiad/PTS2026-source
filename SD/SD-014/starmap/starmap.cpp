#include <bits/stdc++.h>
#include "starmap.h"

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

void init(int c, int t) {
	
}
void starmap(int n, int m, int k, int p, std::vector<int> U, std::vector<int> V) {
	std::vector<std::vector<int>> basis{};
	std::vector<std::vector<int>> eff{};
	std::vector<int> ini{};
	
	for (int u = 0; u < n; u ++) {
		for (int v = u + 1; v < n; v ++) {
			std::vector<int> vec(1 << n);
			for (int s = 0; s < 1 << n; s ++) {
				if ((s >> u & 1) && (s >> v & 1) && __builtin_popcount(s) == k) {
					vec[s] = 1;
				}
			}
			basis.push_back(vec);
			eff.push_back(std::vector<int>(n * (n - 1) / 2));
			eff.back()[eff.size() - 1] = 1;
			bool has = false;
			for (int i = 0; i < m; i ++) {
				if (U[i] == u && V[i] == v) {
					has = true;
					break;
				}
			}
			ini.push_back(has);
		}
	}
	
	std::vector<bool> used(n * (n - 1) / 2);
	std::vector<int> maj, id(n * (n - 1) / 2, -1);
	int i = 0;
	while (i < 1 << n) {
		int j = -1;
		for (int p = 0; p < n * (n - 1) / 2; p ++) {
			if (!used[p] && basis[p][i]) {
				j = p;
				break;
			}
		}
		if (j == -1) {
			++ i;
			continue;
		}
		used[j] = true;
		id[j] = maj.size();
		maj.push_back(i);
		for (int k = 0; k < n * (n - 1) / 2; k ++) {
			if (k != j && basis[k][i]) {
				for (int p = i; p < 1 << n; p ++) {
					basis[k][p] ^= basis[j][p];
				}
				for (int p = 0; p < n * (n - 1) / 2; p ++) {
					eff[k][p] ^= eff[j][p];
				}
			}
		}
		++ i;
	}
	
//	for (int i = 0; i < n * (n - 1) / 2; i ++) {
//		for (int p = 0; p < 1 << n; p ++) {
//			std::cout << basis[i][p] << ' ';
//		}
//		std::cout << std::endl;
//	}
//	std::cout << std::endl;
//	for (int i = 0; i < n * (n - 1) / 2; i ++) {
//		for (int p = 0; p < n * (n - 1) / 2; p ++) {
//			std::cout << eff[i][p] << ' ';
//		}
//		std::cout << std::endl;
//	}
//	std::cout << std::endl;
//	
	const int M = maj.size();
//	for (int i = 0; i < M; i ++) {
//		std::cout << maj[i] << ' ';
//	}
//	std::cout << std::endl;
	int Ans = -1, msk = 0;
	for (int s = 0; s < 1 << M; s ++) {
		int ans = 0;
		for (int i = 0; i < n * (n - 1) / 2; i ++) {
			int xi = ini[i];
			for (int j = 0; j < n * (n - 1) / 2; j ++) {
				if (eff[i][j] && id[j] != -1) {
					xi ^= s >> id[j] & 1;
				}
			}
			ans += xi;
		}
		if (ans > Ans) {
			Ans = ans;
			msk = s;
		}
	}
	
//	std::cout << Ans << ' ' << msk << std::endl;
	
	report(Ans);
	std::vector<int> val(M), real(M);
	for (int i = 0; i < M; i ++) {
		if (msk >> i & 1) {
			val[i] = 1;
		}
	}
	for (int i = 0; i < n * (n - 1) / 2; i ++) {
		if (id[i] != -1) {
			for (int j = 0; j < n * (n - 1) / 2; j ++) {
				if (eff[i][j] && id[j] != -1) {
					real[id[i]] ^= val[id[j]];
				}
			}
		}
	}
	
	for (int i = 0; i < M; i ++) {
		if (real[i]) {
			std::vector<int> v;
			for (int j = 0; j < n; j ++) {
				if (maj[i] >> j & 1) {
					v.push_back(j + 1);
				}
			}
			invert(v);
		}
	}
}

