#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int csd,q,f[510][510];
void init(int c,int t)
{
	csd=c;
	q=t;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
	report(n*(n-1)/2-min((n*(n-1)/2-m)%(k*(k-1)/2),k*(k-1)/2-(n*(n-1)/2-m)%(k*(k-1)/2)));
//	for(int i=1;i<=m;i++)
//	{
//		f[u[i-1]][v[i-1]]=1;
//		f[v[i-1]][u[i-1]]=1;
//	}
//	for(int i=n;i>=k;i--)
//	{
//		for()
//	}
//grader.cpp -o starmap -std=gnu++14 -O2 -static
}
