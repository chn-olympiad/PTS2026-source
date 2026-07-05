#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

namespace kis3
{

const int N = 508;
bool edge[N][N];
int d[N];

void myinvert(vector<int> v)
{
	for(int x : v)
		for(int y : v)
		{
			if(x == y)
				continue;
			d[x] -= edge[x][y];
			edge[x][y] ^= 1;
			d[x] += edge[x][y];
		}
	invert(v);
}

void operate(int x, int y, int z)
{
	assert(x != y && y != z && x != z);
	myinvert({x, y, z});
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
	std::vector<int> v)
{
	assert(k == 3);
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= n; j++)
			if(i != j)
				edge[i][j] = 1;
			else
				edge[i][j] = 0;
	for(int i = 0; i < m; i++)
		edge[u[i]][v[i]] = edge[v[i]][u[i]] = 0;
	int res = 0;
	for(int i = 1; i <= n; i++)
	{
		d[i] = 0;
		for(int j = 1; j <= n; j++)
			d[i] += edge[i][j];
		res += d[i] & 1;
	}
	report(n * (n - 1) / 2 - res / 2);
	for(int x = 1; x <= n; x++)
	{
		int y = 0, z = 0;
		while(d[x] >= 2)
		{
			y = z + 1;
			while(!edge[x][y])
				++y;
			z = y + 1;
			while(!edge[x][z])
				++z;
			operate(x, y, z);
		}
	}
}

}

namespace myspace
{

int cid;

void init(int c, int t)
{
	cid = c;
	return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
	std::vector<int> v)
{
	if(k == 3)
		return kis3::starmap(n, m, k, p, u, v);	
}

}

void init(int c, int t)
{
	return myspace::init(c, t);
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
	std::vector<int> v)
{
	return myspace::starmap(n, m, k, p, u, v);
}