#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c,int t){return ;}
bool h[505][505];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	report(n*(n-1)/2);
	if(k==2)
	{
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) h[i][j]=0;
		for(int i=0;i<m;i++) h[u[i]][v[i]]=h[v[i]][u[i]]=1;
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(!h[i][j]) invert(vector<int>{i,j});
		return ;
	}
}