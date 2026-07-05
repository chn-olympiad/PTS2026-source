#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
const int G[N][N];
void init(int c, int t) {
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
   	for(int i=1;i<=m;i++)
   	{
   		int a=u[i-1],b=v[i-1];
   		G[a][b]=G[b][a]=1;
	}
	for(int i=1;i<=n;i++)
	{
		vector<int> s;
		for(int j=1;j<=n;j++)
		{
			if(i==j)
			continue;
			if(!G[i][j])
			{
				s.push_back(j);
			}
		}
		int sz=s.size();
		for(int j=0;j<=sz/2-1;j++)
		{
			vector<int> ss;
			int c=s[j*2],d=s[j*2+1];
			G[i][j]=0;
			
		}
	}
}
