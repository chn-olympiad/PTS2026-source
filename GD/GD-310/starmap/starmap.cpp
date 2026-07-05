#include "starmap.h"
void init(int c, int t)
{
	return;
}
bool ee[520][520];
struct node{
	int a, b, c;
	node(int A, int B, int C): a(A), b(B), c(C){}
};
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
	if(k == 3)
	{
		int as = m;
		for(int i = 1; i <= n; i++)
			for(int j = 1; j <= n; j++)
				ee[i][j] = false;
		for(int i = 0; i < m; i++)
			ee[u[i]][v[i]] = ee[v[i]][u[i]] = true;
		std::vector<node> rr;
		for(int i = 1; i <= n; i++)
		{
			std::vector<int> r;
			for(int j = 1; j <= n; j++)
				if(i != j && ee[i][j] == false)
					r.emplace_back(j);
			for(int j = 1; j < r.size(); j += 2)
			{
				ee[i][r[j]] = ee[r[j]][i] = true;
				ee[i][r[j-1]] = ee[r[j-1]][i] = true;
				if(ee[r[j]][r[j-1]])
					ee[r[j]][r[j-1]] = ee[r[j-1]][r[j]] = false, as++;
				else
					ee[r[j]][r[j-1]] = ee[r[j-1]][r[j]] = true, as += 3;
				rr.emplace_back(i, r[j-1], r[j]);
			}
		}
		report(as);
		for(auto i:rr)
			invert({i.a, i.b, i.c});
		return;
	}
	int as = n*(n-1)/2;
	if(k*(k-1)/2%2 == 0)
	{
		if(m%2 != n*(n-1)/2%2)
			as--;
	}
	as = std::min((long long)as, m+k*(k-1ll)/2*p);
	report(as);
}
