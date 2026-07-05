#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

typedef long long LL;

const int N = 510;

int C;
int a[N], d[N], G[N][N];

void init(int c, int t) { C = c; }

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	//if(5 <= C && C <= 7) {
		for(int i = 0; i < m; ++ i) {
			if(u[i] == 1 || v[i] == 1) a[u[i] + v[i] - 1] = 1;
			else { ++ d[u[i]]; ++ d[v[i]]; }
		}
		int ans = (n - 1) * (n - 2) / 2, cnt = 0;
		vector<int> b;
		for(int i = 2; i <= n; ++ i) {
			int cur = n - 2 - d[i];
			if(!((cur & 1) ^ a[i])) {
				++ cnt; b.push_back(i);
			} else ++ ans;
		}
		ans += cnt / 2;
		report(ans);
		for(int i = 2; i <= n; ++ i)
			for(int j = i + 1; j <= n; ++ j)
				if(!G[i][j]) invert(vector<int>{1, i, j});
		for(int i = 1; i + 1 < b.size(); i += 2)
			invert(vector<int>{1, b[i], b[i + 1]});
	//}
}
