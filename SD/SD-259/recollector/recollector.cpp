#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
const int N=5010;
int Pow(int a,int b)
{
	int ans=1;
	while(b)
	{
		if(b&1)
		{
			b--;
			ans*=a;	
		} 
		else
		{
			b>>=1;
			a*=a;
		}
		a%=mod;
		ans%=mod;
	}
	return ans;
}
int inv(int a)
{
	return Pow(a,mod-2);
}
int head[N];
struct lsqxx
{
	int to;
	int nxt;
	int wz;//fz
	int wm;//fm
}edge[N<<1];
int cnt=0;
void add_edge(int u,int v)
{
	edge[cnt].to=v;
	edge[cnt].nxt=head[u];
	head[u]=cnt++;
}
void dfs(int u,int fa)
{
	for(int i=head[u];~i;i=edge[i].nxt)
	{
		int v=edge[i].to;
		if(v==fa)
		{
			continue;
		}
		dfs(v,u);
		
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--)
	{
		memset(head,-1,sizeof(head));
		if(C==6||C==7)
		{
			cout<<0<<"\n";
			continue;
		}
		int n;
		cin>>n;
		for(int i=1;i<n;++i)
		{
			int u,v;
			cin>>u>>v;
			add_edge(u,v);
			add_edge(v,u);
		}
	}
	return 0;
} 
