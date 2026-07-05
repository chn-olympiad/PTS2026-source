#include "starmap.h"
using namespace std;
bool g[505][505];
void init(int c,int t)
{
	return;
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v)
{
	report(max(n*(n-1)/2,m+p));
	for(int i = 0; i < m; i++)
	{
		g[u[i]][v[i]] = true;
	}
	for(int i = 1; i <= n; i++)
	{
		for(int j = 1; j < i; j++)
		{
			if(!g[i][j]) invert({i,j});
		}
	}
}
