#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
#include<vector>
#define mod 998244353
#define int signed int
using namespace std;
int cid,T,n,f[5111][5111],F[5111],FT[5111],siz[5111],heav[5111],inv[5111];
vector <int> g[5111];
inline void MOD(int &x)
{
	x=(x>=mod?x-mod:x);
}
int poww(int a,int b)
{
	int ret=1;
	while(b)
	{
		if(b&1)
		{
			ret=1ull*ret*a%mod;
		}
		a=1ull*a*a%mod;
		b>>=1;
	}
	return ret;
}
void dfs(int u,int fa)
{
	int son=0;
	for(int v:g[u])
	{
		if(v==fa) continue;
		son++;
		dfs(v,u);
		siz[u]+=siz[v];
	}
	if(!son)
	{
		f[u][1]=1;
		siz[u]=1;
		return;
	}
	for(int i=0;i<=siz[u];i++) F[i]=0;
	siz[u]=0;
	F[0]=1;
	for(int v:g[u])
	{
		if(v==fa) continue;
		for(int i=siz[u];i>=0;i--)
		{
			int WF=F[i];
			F[i]=0;
			for(int j=0;j<=siz[v];j++)
			{
				MOD(F[i+j]+=1ull*WF*f[v][j]%mod);
			}
		}
		siz[u]+=siz[v];
	}
//	for(int i=0;i<=siz[u];i++)
//	{
//		cerr<<"F "<<u<<" "<<i<<" : "<<F[i]<<"\n";
//	}
	for(int v:g[u])
	{
		if(v==fa) continue;
		for(int i=0;i<=siz[u];i++)
		{
			FT[i]=F[i];
		}
		siz[u]-=siz[v];
		int lw=0,ny=0,top=0;
		for(int i=0;i<=siz[v];i++)
		{
			if(f[v][i])
			{
				lw=i;
				ny=poww(f[v][lw],mod-2);
				top=siz[u]+lw;
				break;
			}
		}
		for(int i=0;i<=siz[u];i++)
		{
			FT[i]=1ull*FT[i+lw]*ny%mod;
			for(int j=lw+1;j<=siz[v]&&i+j<=top;j++)
			{
				MOD(FT[i+j]+=mod-1ull*FT[i]*f[v][j]%mod);
			}
		}
//		for(int i=0;i<=siz[u];i++)
//		{
//			cerr<<">> "<<u<<"-"<<v<<" "<<i<<" : "<<FT[i]<<"\n";
//		}
		for(int i=0;i<=siz[u];i++)
		{
			for(int j=0;j<=siz[v];j++)
			{
				int val=1ull*FT[i]*f[v][j]%mod*j%mod*inv[i+j]%mod;
				MOD(heav[v]+=val);
				MOD(f[u][j+1]+=val);
			}
		}
		siz[u]+=siz[v];
	}
	siz[u]++;
//	for(int i=0;i<siz[u];i++)
//	{
//		cout<<u<<" "<<i<<" : "<<f[u][i]<<"\n";
//	}
}
signed main()
{
//	freopen("recollector7.in","r",stdin);
//	freopen("recollector7.out","w",stdout);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>cid>>T;
	inv[0]=inv[1]=1;
	for(int i=2;i<=5000;i++)
	{
		inv[i]=1ull*inv[mod%i]*(mod-mod/i)%mod;
	}
	while(T--)
	{
		cin>>n;
		for(int i=0;i<=n;i++)
		{
			g[i].clear();
			heav[i]=0;
			for(int j=0;j<=n;j++)
			{
				f[i][j]=0;
			}
		}
		for(int i=1,u,v;i<n;i++)
		{
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,-1);
		int ans=0;
		for(int i=2;i<=n;i++)
		{
//			cerr<<i<<" : "<<heav[i]<<" "<<siz[i]*(mod+1-heav[i])<<"\n";
			MOD(ans+=1ull*siz[i]*(mod+1-heav[i])%mod);
		}
		cout<<(ans+mod)%mod<<"\n";
	}
}
/*
考虑每条边被经过的概率
算出这条边是轻边的概率后，对期望的贡献就是子树大小
考虑算是重边的概率
f_{i,j} 表示 i 重链长 j 的概率
转移枚举前后缀，背包卷起来
不是，直接退背包即可，得到其他子树的和的概率，再枚举自己的长度，这样复杂度是啥？
相当于选我一个儿子，选其他人一个儿子，一对点有 2 的贡献，那是 n^2 
关键：不能有来自同一子树的贡献 
*/ 
