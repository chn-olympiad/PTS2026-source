#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int id,rd[505];
void init(int c,int t){id=c;}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	memset(rd,0,sizeof(rd));
	int w=(k-1)%2;
	for(int i=0;i<m;i++) rd[u[i]]++,rd[v[i]]++;
	int ans=0;
	for(int i=1;i<=n;i++)
	{
		if(w==0) ans+=rd[i]+(n-1-rd[i])/2*2;
		else ans+=n-1;
	}
	ans/=2;
	report(ans);
}
