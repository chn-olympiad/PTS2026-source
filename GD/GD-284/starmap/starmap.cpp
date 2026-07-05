#include "starmap.h"
#include <bits/stdc++.h>

typedef unsigned long long ull;
typedef long long ll;

bool edge[10][10];
int n, m, k;
bool chosen[10];
std::vector<ull> op;

void init(int c, int t) {
    return;
}

ull compress() {
	ull bin = 0;
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			if (edge[i][j]) {
				bin |= i * n + j;
			}
		}
	}
	return bin;
}

void decompress(ull bin) {
	for (int i = 0; i < n * n; ++i) {
		int u = i / n, v = i % n;
		edge[u][v] = (bin >> i) & 1;
	}
}

void dfs(int u, int now) {
	if (now == k) {
		ull ans = 0;
		for (int i = 0; i < n; ++i) {
			for (int j = i + 1; j < n; ++j) {
				if (chosen[i] && chosen[j]) {
					ans |= 1 << (i * n + j);
					ans |= 1 << (j * n + i);
				}
			}
		}
		op.push_back(ans);
		return;
	}
	if (u >= n) return;
	chosen[u] = 1;
	dfs(u + 1, now + 1);
	chosen[u] = 0;
	dfs(u + 1, now);
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    ::n = n;
    ::m = m;
    ::k = k;
    op.clear();
    decompress(0);
    for (int i = 0; i < m; ++i) {
    	edge[u[i] - 1][v[i] - 1] = edge[v[i] - 1][u[i] - 1] = true;
	}
	std::queue<std::pair<ull, int>> q;
	std::map<ull, int> last;
	q.emplace(compress(), 0);
	ll ans = 0;
	dfs(0, 0);
//	std::cerr << "Exploring Os\n";
//	for (auto o : op) std::cerr << o << "\n";
//	std::cerr << "\n";
	while (true) {
		ull state;
		int step;
		std::tie(state, step) = q.front();
		q.pop();
		ans = std::max(ans, (ll)__builtin_popcount(state) >> 1);
//		std::cerr << step << "\n";
		if (step >= p) break;
		for (auto o : op) {
			q.emplace(o ^ state, step + 1);
		}
	}
//	std::cerr << "ANS = " << ans << "\n";
	report(ans);
}
