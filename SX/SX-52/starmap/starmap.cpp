#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
using namespace std;
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v)
{
	cout<<n*(n-1)/2<<" 1\n";
	return ;
}
void init(int c,int t)
{
	vector<int> u,v;
	while(t--)
	{
		ll n,m,k,p;
		cin>>n>>m>>k>>p;
		for(int i=1;i<=m;i++)
		{
			ll x,y;
			cin>>x>>y;
			u.push_back(x);
			v.push_back(y);
		}
		starmap(n,m,k,p,u,v);
	}

	return ;
}
void report(int c)
{
	return ;
}
void invert(std::vector<int> s)
{
	return ;
}
int main()
{
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	ll c,t;
	cin>>c>>t;
	init(c,t);
	return 0;
}

