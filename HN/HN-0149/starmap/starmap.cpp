#include "starmap.h"

void init(int c, int t) {
	return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
	std::vector<int> v) {
	int N = 20;
	bool f[N][N];
	for(int i = 1; i <= n; i++){
		for(int j = 1; j <= n; j++) f[i][j] = 0;
	}
	for(int i = 0; i < m; i++) f[std::min(u[i], v[i])][std::max(u[i], v[i])] = 1;
	int ans = m;
	std::vector<std::vector<int> > ansi;
	while(p--){
		int mn = k * (k - 1) / 2;
		std::vector<int> mni;
		for(int i = 1; i < (1 << n); i++){
			int cnt = 0;
			for(int j = 0; j < n; j++) cnt += i >> j & 1;
			if(cnt == k){
				std::vector<int> v;
				for(int j = 0; j < n; j++) if(i >> j & 1) v.push_back(j + 1);
				int sum = 0;
				for(int i = 0; i < k; i++){
					for(int j = i + 1; j < k; j++) sum += f[v[i]][v[j]];
				}
				if(sum < mn) mn = sum, mni = v;
			}
		}
		if(mn >= k * (k - 1) / 2 - mn) break;
		ans += k * (k - 1) / 2 - mn - mn;
		for(int i = 0; i < k; i++){
			for(int j = i + 1; j < k; j++) f[mni[i]][mni[j]] ^= 1;
		}
		ansi.push_back(mni);
	}
	report(ans);
	for(std::vector<int> i : ansi) invert(i);
}
