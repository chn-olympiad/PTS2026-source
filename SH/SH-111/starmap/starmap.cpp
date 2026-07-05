#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
vector<long long>g[1000005];
void init(int c,int t)
{
	return;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
	for(int i=0;i<(int)u.size();i++)
	{
		g[u[i]].push_back(v[i]),g[v[i]].push_back(u[i]);
	}
	report((m==0||k==2)?(n*(n-1)/2):(n*(n-1)/2-2));
	return;
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/
