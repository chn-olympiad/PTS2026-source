#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long 
#define endl putchar('\n')
#define ygkg putchar(' ')
using namespace std;
ll cid,T;
void init(int c, int t)
{
	cid=c,T=t;
    return;
}
ll d[515];
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v)
{
	memset(d,0,sizeof(ll)*(n+1));
	for(ll x:u) ++d[x];
	for(ll x:v) ++d[x];
	ll sum=0;
	for(ll i=1;i<=n;++i)
		if((n-1-d[i])&1) ++sum;
    if(k&1) report(n*(n-1)/2-sum/2);
    else report(n*(n-1)/2-((sum/2)&1));
}
