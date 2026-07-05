#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=510;
vector<int> e[N];
int C,T;
void init(int c, int t)
{
	C=c;T=t;
	return;
}

void starmap(int n, int m, int k, int p,vector<int> u,vector<int> v)
{
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=0;i<m;i++)
	{
		e[u[i]].push_back(v[i]);
		e[v[i]].push_back(u[i]);
	}
	if(k==2) {report(n*(n-1)/2);return;}
	if(k==3)
	{
		int ans=n*(n-1)/2-m;
		if(m%3==0) report(ans+m);
		else report(ans+m-1);
		return;
	}
}

void report(int c);
void invert(std::vector<int> s);
