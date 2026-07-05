#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

const int MAXN = 505;
int id = 0, deg[MAXN];

void init(int c, int t){
    id = c; return;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
	for(int i = 1; i <= n; ++i) deg[i] = 0;
	for(int i = 1; i <= m; ++i) deg[u[i]]++, deg[v[i]]++;
	int cnt[2] = {0, 0};
	for(int i = 1; i <= n; ++i) cnt[deg[i] & 1]++;
	if(n & 1) report(n * (n - 1) / 2 - cnt[1] / 2);
	else report(n * (n - 1) / 2 - cnt[0] / 2);
}
