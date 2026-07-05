//GZ-019 贵阳市第三实验中学 刘明远 
#include<bits/stdc++.h>
using namespace std;

#define mod 998244353
long long mln[5005]/*mln[i]节点i重链长的期望*/,dis[5005],n,ans;
long long tot[5005];
vector<int> edge[5005];

long long qpow(long long x,int a)
{
	long long res=1;
	while(a)
	{
		if(a&1) res=(res*x)%mod;
		x=x*x%mod;
		a>>=1;
	}
	return res;
}

void init(int u,int fa)
{
	mln[u]=1;
	tot[u]=1;
	for(int i=0;i<edge[u].size();i++)
	{
		int v=edge[u][i];
		if(v==fa) continue;
		init(v,u);
		tot[u]+=tot[v];
		dis[u]+=mln[v];
	}
	if(edge[u].size()==1) return ;
	long long sum=0;
//	cout<<"&"<<u<<endl;
	for(int i=0;i<edge[u].size();i++){
		int v=edge[u][i];
		if(v==fa) continue;
//		cout<<"^"<<v<<' '<<mln[v]<<endl;
		(ans+=tot[v]*(dis[u]-mln[v])%mod*qpow(dis[u],mod-2)%mod)%=mod;
		(sum+=mln[v]*mln[v]%mod)%=mod;
	}
//	cout<<endl;
	mln[u]+=sum*qpow(dis[u],mod-2)%mod;
}

//void dfs(int u,int fa)
//{
//	if(u!=1)
//	{
//		tot[u]=tot[fa]+(dis[fa]-mln[u])*(qpow(dis[fa],mod-2));
//	}
//	for(int i=0;i<edge[u].size();i++)
//	{
//		int v=edge[u][i];
//		if(v==fa) continue;
//		dfs(v,u); 
//	}
//}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--)
	{
		cin>>n;
		ans=0;
		for(int i=1;i<=n;i++){
			dis[i]=mln[i]=tot[i]=0;
			edge[i].clear();
		}
		bool fl=1;
		for(int i=1;i<n;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			edge[u].push_back(v);
			edge[v].push_back(u);
			if(u!=i||v!=i+1) fl=false;
		}
		if(fl){
			printf("0\n");
			continue;
		}
		tot[1]=0;
		init(1,0);
//		dfs(1,0);
//		for(int i=1;i<=n;i++)
//		{
//			cout<<"*"<<dis[i]<<' '<<mln[i]<<endl;
//		}
//		long long ans=0;
//		for(int i=1;i<=n;i++){
//			ans=(ans+tot[i]%mod)%mod;
//		}
//		cout<<endl;
		printf("%lld\n",ans);
	}
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
