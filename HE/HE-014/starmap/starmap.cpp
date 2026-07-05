#include <bits/stdc++.h>
#include "starmap.h"
const int N = 501;
int C;
void init(int c, int t);
{
	C = c;
}
bool g[N][N];
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
	memset(g, false, sizeof g);
	for (int i = 0; m--; i++)
		g[u[i]][v[i]] = g[v[i]][u[i]] = true;
	
}
