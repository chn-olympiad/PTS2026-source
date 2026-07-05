#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

const int N=505;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v)
{
	if(k==3)
	{
		static bitset<N>vs[N];
		for(int i=1;i<=n;i++)
		{
			vs[i].reset();
			for(int j=1;j<=n;j++)
				if(i!=j)
					vs[i].set(j);
		}
		for(int i=0;i<m;i++)
			vs[u[i]].reset(v[i]),vs[v[i]].reset(u[i]);
		int ls=0,c=0;
		for(int i=1;i<=n;i++)
		{
			if(vs[i].count()&1)
			{
				if(ls)
					vs[i].flip(ls),vs[ls].flip(i),ls=0,++c;
				else
					ls=i;
			}
		}
		report(n*(n-1)/2-c);
		for(int i=1;i<=n;i++)
		{
			int ls=0;
			for(int j=i+1;j<=n;j++)
			{
				if(vs[i][j])
				{
					if(ls)
					{
						vs[j].flip(ls),vs[ls].flip(j);
						vs[i].flip(j),vs[j].flip(i);
						invert({i,j,ls}),ls=0;
					}
					else
						ls=j;
				}
			}
		}
	}
}
