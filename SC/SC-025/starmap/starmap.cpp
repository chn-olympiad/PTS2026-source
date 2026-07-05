#include "starmap.h"
#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
#define pii pair<int,int>
#define mp make_pair
using namespace std;
const int N=1010;
int used,id;
void init(int c, int t) {
    return;
}namespace N8
{
	int P[N],trans[N][N];
	bool insert(int x,int len)
	{
		per(i,len,1)
		if((x>>i)&1)
		{
			if(P[i])
			{
				x^=P[i];
			}
			else
			{
				P[i]=x;
				return  1;
			}
		}
		return 0;
	}
	void getans(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
	{
		rep(i,1,n*(n-1)/2)P[i]=0;
		vector<pii>edge;
		rep(i,1,n)
		rep(j,1,i-1)
		edge.pb(mp(i,j)),trans[i][j]=edge.size();
		vector<int>imp;
		rep(S,0,(1<<n)-1)
		if(__builtin_popcount(S)==k)
		{
			int res=0;
			for(auto [i,j]:edge)
				if(((S>>i-1)&1)&&((S>>j-1)&1))
				{
					res|=(1<<trans[i][j]);
				}
			if(insert(res,n*(n-1)/2))
			{
				imp.pb(res);
			}
		}
		int len=(imp.size());
		int now=0;
		rep(i,0,m-1)
		{
			if(u[i]<v[i])swap(u[i],v[i]);
			now|=(1<<trans[u[i]][v[i]]);
		}
		int ans=0;
		int pos=0;
		rep(i,1,(1<<len)-1)
		{
			int u=(i^(i/2));
			int lst=((i-1)^((i-1)/2));
			int delta=__lg(u^lst);
			now^=imp[delta];
			if(__builtin_popcount(now)>ans)
			{
				ans=__builtin_popcount(now);
				pos=u;
			}
		}
		//cerr<<ans<<" "<<pos<<" "<<len<<'\n';
		rep(S,0,len-1)
		if((pos>>S)&1)
		{
//			cerr<<i<<' ';
			vector<bool>vis;
			vis.resize(n+1);
			rep(i,1,n)
			rep(j,1,i-1)
			if((imp[S]>>trans[i][j])&1)
			{
				vis[i]=1;vis[j]=1;
				
			}
			vector<int>vec;
			rep(i,1,n)
			if(vis[i])vec.pb(i);
//			for(auto u:vec)cerr<<u<<" ";cerr<<'\n';
		}
		report(ans);
		rep(S,0,len-1)
		if((pos>>S)&1)
		{
			vector<bool>vis;
			vis.resize(n+1);
			rep(i,1,n)
			rep(j,1,i-1)
			if((imp[S]>>trans[i][j])&1)
			{
				vis[i]=1;vis[j]=1;
				
			}
			vector<int>vec;
			rep(i,1,n)
			if(vis[i])vec.pb(i);
			invert(vec);
		}
	}
}
namespace K3
{
	int d[N];
	bool e[N][N];
	void getans(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
	{
		rep(i,1,n)
		rep(j,1,n)
		e[i][j]=(i!=j);
		rep(i,0,m-1)
		{
			e[u[i]][v[i]]=e[v[i]][u[i]]=0;
		}
		rep(i,1,n)
		{
			d[i]=0;
			rep(j,1,n)
			d[i]+=e[i][j];
		}
		vector<vector<int>>ans;
		rep(ti,1,n*(n-1)/2)
		{
			rep(i,1,n)
			{
				if(d[i]>=2)
				{
					int u=0,v=0;
					rep(j,1,n)
					if(e[i][j])
					{
						if(!u)u=j;
						else v=j;
					}
					vector<int>vec;vec.pb(u);vec.pb(v);vec.pb(i);
					ans.pb(vec);
					e[u][v]^=1;
					e[v][u]^=1;
					e[i][u]^=1;
					e[u][i]^=1;
					e[i][v]^=1;
					e[v][i]^=1;
					d[i]-=2;
					if(!e[u][v])
					{
						d[u]-=2;
						d[v]-=2;
					}
					break;
				}
			}
		}
		int cnt=0;
		rep(i,1,n)
		rep(j,1,i-1)
		if(e[i][j])cnt++;
		report(n*(n-1)/2-cnt);
		for(auto u:ans)
		{
			invert(u);
		}
//		cout<<n*(n-1)/2-cnt;
	}
}
/*
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    report(6);
    invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});
}*/

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
	if(k==3)
	{
		K3::getans(n,m,k,p,u,v);
	}
	else if(n<=8)
	{
		N8::getans(n,m,k,p,u,v);
	}
}