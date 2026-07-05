// starmap

#include <bits/stdc++.h>
#include "starmap.h"
//#include "grader.cpp" // !!!!!!!!!!!!!!!!!!!!!!!!!

using namespace std;

const int N = 505;

int T;
int g[N][N];

vector <vector <int> > way[4];

vector <int> sample(int n, int k)
{
	set <int> idx;
	set <int> ::iterator it;
	vector <int> vec;
	for (; idx.size() < k; idx.insert(rand() % n + 1));
	for (it = idx.begin(); it != idx.end(); it ++)
		vec.push_back(*it);
	return vec;
}

void init(int c, int t)
{
	T = t;
	srand(42);
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
//	clog << n << " " << m << " " << k << " " << p << endl;
	int ans = 0;
	int res = 0;
	for (int t = 0; t <  4; t ++) way[t].clear();
	for (int t = 0; t <  4; t ++)
	{
		for (int i = 1; i <= n; i ++)
			for (int j = 1; j <= n; j ++)
				g[i][j] = 0;
		for (int i = 0; i <  m; i ++)
		{
			g[u[i]][v[i]] = 1;
			g[v[i]][u[i]] = 1;
		}
//		clog << "D-" << endl;
		for (int i = 1; way[t].size() < p && i * k * T <= 2e6; i ++)
		{
			vector <int> smp = sample(n, k);
			int cnt[2] = {0, 0};
			for (int i = 0; i < k; i ++)
				for (int j = 0; j < k; j ++)
					if (i != j)
						cnt[g[smp[i]][smp[j]]] ++;
			if (cnt[0] <= cnt[1]) continue;
			way[t].push_back(smp);
			for (int i = 0; i < k; i ++)
				for (int j = 0; j < k; j ++)
					if (i != j)
						g[smp[i]][smp[j]] ^= 1;				
		}
//		clog << "D--" << endl;
		int cnt = 0;
		for (int i = 1; i <= n; i ++)
			for (int j = 1; j <= n; j ++)
				if (i != j)
					cnt += g[i][j];
		if (cnt > ans)
		{
			ans = cnt;
			res = t;
		}
	}
//	clog << "Done" << endl;
	report(ans / 2);
	for (int i = 0; i < way[res].size(); i ++)
		invert(way[res][i]);
}
