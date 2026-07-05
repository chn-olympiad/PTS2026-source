#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c,int t)
{
	return;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	int sum;
	sum=m;
	long long w=n*(n-1)/2;
	long long c=k*(k-1)/2;
	if((long long)m+p*c>=w-(c-m%c)) sum=w-(c-m%c);
	else sum+=p*c; 
	report(sum);
	vector<int> e[505];
	for(int i=1;i<=m;i++)
	{
		int a=u[i],b=v[i];
		e[a].push_back(b);
		e[b].push_back(a);
	}
}
