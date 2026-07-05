#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t;
int n;
vector<int>e[5005];
int l[5005];
int p[5005];
const int mod=998244353;
int ans;
int ksm(int a,int b)
{
	int mul=1;
	while(b)
	{
		if(b&1)
		{
			mul*=a;
			mul%=mod;
		}
		a*=a;
		a%=mod;
		b>>=1;
	}
	return mul;
}
void con(int u,int fa)
{
	l[u]=1;
	int mx=0;
	int sum=0;
	for(auto v:e[u])
		if(v!=fa)
		{
			con(v,u);
			mx=max(mx,l[v]);
			sum+=l[v];
		}
	int k=ksm(sum,mod-2);
	l[u]+=mx;
	for(auto v:e[u])
		if(v!=fa)
			p[v]=l[v]*k%mod;
}
void dfs(int u,int fa,int sum,int f)
{
	ans+=sum*f%mod;
	ans%=mod;
	for(auto v:e[u])
		if(v!=fa)
		{
			dfs(v,u,sum,f*p[v]);
			for(auto id:e[u])
				if(id!=fa&&id!=v)
					dfs(id,u,sum+1,f*p[v]);
		}
}
signed main()
{
	/*
	
	
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
furry

	*/
//	cout<<17*ksm(10,mod-2)%mod+4<<"\n";
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	if(c<=25)
	{
		while(t--)
		{
			ans=0;
			for(int i=1;i<=n;i++)
			{
				e[i].clear();
				p[i]=0;
			}
			
			scanf("%lld",&n);
			for(int i=1;i<n;i++)
			{
				int u,v;
				scanf("%lld%lld",&u,&v);
				e[u].push_back(v);
				e[v].push_back(u);
			} 
			con(1,0);
			dfs(1,0,0,1);
			cout<<ans<<"\n";
		}
	}//ÀÏÌì±£ÓÓ 
	return 0;
}
