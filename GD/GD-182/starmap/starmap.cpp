#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c,int t);
void init(int c,int t)
{
	
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v);
void report(int c);
void invert(std::vector<int> s);
int e[510][510],du[510];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) e[i][j]=0;
	for(int i=1;i<=n;i++) e[i][i]=1;
	for(int i=0;i<m;i++)
	{
		e[u[i]][v[i]]=e[v[i]][u[i]]=1;
		du[u[i]]++;du[v[i]]++;
	}
	int ans=0;
	for(int i=1;i<=n;i++)
	{
		if(du[i]%2==(n-1)%2) ans+=n-1;
		else ans+=n-2;
	}
	for(int i=1;i<=n;i++)
	{
		int cnt=0,pos[2];
		for(int j=1;j<=n;j++)
		{
			if(e[i][j]) continue;
			pos[cnt]=j;
			cnt=!cnt;
			if(!cnt)
			{
				vector<int> s;
				s.push_back(pos[0]);
				s.push_back(pos[1]);
				s.push_back(i);
				e[pos[0]][pos[1]]^=1;
				e[pos[1]][pos[0]]^=1;
				e[pos[0]][i]^=1;
				e[i][pos[0]]^=1;
				e[pos[1]][i]^=1;
				e[i][pos[1]]^=1;
			}
		}
	}
	report(ans/2);
}
