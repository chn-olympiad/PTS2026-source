#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int mypow(int a,int k)
{
	a%=mod;
	if(k==0)return 1;
	int res=a;k--;
	while(k)
	{
		if(k&1)res=(res*a)%mod;
		a=(a*a)%mod;
		k>>=1;
	}
	return res;
}
const int N=5050;
int P[N];//点u到点v之间选边的编号为i,P[i]表示选择这个边为轻边的概率
int f[N][N];//子树i与i通过重边相连的点为j的概率 
int dp[N][N];//点i到根有i条轻边的概率 
int dep[N];//子树i最大深度 
struct S{
	int u,id;
}; 
vector<S>G[N];
int n;
void init(int u,int fa)//计算P
{
	dep[u]=1;
	if(G[u].size()==1 && G[u][0].u==fa)
	{
		f[u][1]=1;
		return ;
	}
	int as=1;//所有组合情况 
	for(auto i:G[u])
	{
		if(i.u==fa)continue;
		init(i.u,u);
		dep[u]=max(dep[u],dep[i.u]+1);
		as=(as*dep[i.u])%mod;
	}
	int sum=0;
	for(auto i:G[u])
	{
		if(i.u==fa)continue;
		int cnt=(as*mypow(dep[i.u],mod-2))%mod;//其它方案数 
		cnt*=((dep[i.u]*(dep[i.u]+1))/2)%mod;//所有方案之和 
		cnt%=mod;
//		if(u==1)cout<<i.u<<" "<<cnt<<"\n";
		sum=(sum+cnt)%mod;//所有点都贡献一次 
	}
	int num=sum;
//	sum=mypow(sum,mod-2);
//	cout<<u<<" "<<sum<<" = "<<num<<"\n";
	for(auto i:G[u])
	{
		if(i.u==fa)continue;
		int v=i.u;
		int id=i.id;
		for(int k=1;k<=dep[v]+1;k++)
		{
			int p=(k-1);
			int cnt=(as*mypow(dep[i.u],mod-2))%mod;//其它方案数
			cnt*=((dep[i.u]*(dep[i.u]+1))/2-(k-1))%mod;
			p=(p*f[v][k-1])%mod;
			p=(p*mypow((sum-cnt)%mod,mod-2))%mod;
//			cout<<v<<" "<<k<<" "<<p<<"\n"; 
//			if(id==1)cout<<k<<"="<<p<<"\n";
			P[id]=(P[id]+p)%mod;
			f[u][k]=(f[u][k]+p)%mod;
		}
	}
}
void solve()
{
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		P[i]=0;
		G[u].push_back({v,i});
		G[v].push_back({u,i});
	}
	memset(dp,0,sizeof dp);
	memset(f,0,sizeof f);
//	cout<<"ran\n";
	init(1,0);
	//2026/3/7 13:26 假了 
//	for(int i=1;i<=n;i++)
//	{
//		for(int j=1;j<=dep[i];j++)
//		{
//			cout<<f[i][j]<<" ";
//		}
//		cout<<"\n";
//	}
//	for(int i=1;i<n;i++)cout<<P[i]<<" ";
//	cout<<"\n";
//	cout<<mypow(2,mod-2)<<" "<<(2*mypow(3,mod-2))%mod<<" "<<mypow(3,mod-2)<<"\n"; 
	for(int i=1;i<=n;i++)G[i].clear();
}
signed main()
{
	freopen("recollector.in","r",stdin);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int C,T;
	cin>>C>>T;
	while(T--)solve();
	return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5
*/