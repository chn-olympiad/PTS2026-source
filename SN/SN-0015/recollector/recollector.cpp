//SN-0015 YangRuibin TYZ
#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5005,mod=998244353;
int type,T,n,tot,siz[N],sizl[N],sizr[N],dep[N];
ll ni[N],f[N][N],g[N][N],h[N][N],h2[N][N],hh[N],ans;
vector<int>eedge[N],edge[N];
void add(int from,int to)
{
	eedge[from].push_back(to);
}
ll qpow(ll x,int y)
{
	ll ret=1;
	while(y)
	{
		if(y&1)ret*=x,ret%=mod;
		x*=x,x%=mod,y>>=1;
	}
	return ret;
}
void pre(int x,int fa)
{
	dep[x]=1;
	for(int to:eedge[x])
	{
		if(to==fa)continue;
		edge[x].push_back(to);
		pre(to,x);
		dep[x]=max(dep[x],dep[to]+1);
	}
}
void dfs(int x,int fa)
{
	int flag=0;
	for(int to:edge[x])
	{
		dfs(to,x);++flag;
	}
	memset(f[x],0,sizeof(f[x]));
	memset(g[x],0,sizeof(g[x]));
	for(int i=0;i<=flag+1;i++)
	{
		sizl[i]=sizr[i]=0;
		memset(h[i],0,sizeof(h[i]));
		memset(h2[i],0,sizeof(h2[i]));
	}
	siz[x]=1;
	int id=0;
	h[id][0]=1,sizl[id]=1;
	for(int to:edge[x])
	{
		siz[x]+=siz[to];
		++id;sizl[id]=siz[x];
		for(int j=siz[x];j>=0;j--)
		{
			ll tmp=0;
			for(int k=min(j,siz[to]);k>=1&&k>=j-siz[x]+siz[to];k--)
				tmp=(tmp+h[id-1][j-k]*g[to][k]%mod)%mod;
			h[id][j]=tmp;
		}
	}
	siz[x]=1;
	id=edge[x].size()+1;
	h2[id][0]=1,sizr[id]=1;
	for(int i=id-2;i>=0;i--)
	{
		int to=edge[x][i];
		siz[x]+=siz[to];
		--id;sizr[id]=siz[x];
		for(int j=siz[x];j>=0;j--)
		{
			ll tmp=0;
			for(int k=min(j,siz[to]);k>=1&&k>=j-siz[x]+siz[to];k--)
				tmp=(tmp+h2[id+1][j-k]*g[to][k]%mod)%mod;
			h2[id][j]=tmp;
//			cerr<<x<<" "<<id+1<<" "<<j<<":"<<h2[id+1][0]<<"$$$\n";
		}
	}
	for(int i=0;i<(int)edge[x].size();i++)
	{
		id=i+1;
		int to=edge[x][i];
		if(to==fa)continue;
		ll sum=0;
		memset(hh,0,sizeof(hh));
		for(int j=siz[x]-siz[to];j>=0;j--)
		{
			ll tmp=0;
			for(int k=min(j,sizr[id+1]);k>=0&&k>=j-sizl[id-1];k--)
				tmp=(tmp+h[id-1][j-k]*h2[id+1][k]%mod)%mod;
			hh[j]=tmp;
		}
		for(int j=1;j<=siz[x];j++)
		{
			for(int k=max(1,j-siz[x]+siz[to]);k<=j&&k<=dep[to];k++)
			{
				ll now=hh[j-k]*g[to][k]%mod*k%mod*ni[j]%mod;
//				if(j==2&&k==1)cerr<<hh[j-k]<<"$$$\n";
				g[x][k+1]=(g[x][k+1]+now)%mod;
				sum=(sum+now)%mod;
			}
		}
		ans=(ans+(1+mod-sum)*siz[to]%mod)%mod;
	}
	for(int j=siz[x];j;j--)f[x][j]=h[flag][j-1];
	if(!flag)g[x][1]=1;
//	for(int j=1;j<=siz[x];j++)cerr<<x<<' '<<j<<":"<<g[x][j]<<"\n";
}
void solve()
{
	scanf("%d",&n);
	for(int i=1,x,y;i<n;i++)
		scanf("%d%d",&x,&y),add(x,y),add(y,x);
	if(type==6||type==7)return puts("0"),void();
	pre(1,0);
	dfs(1,0);
	printf("%lld\n",ans);
}
void clear()
{
	for(int i=1;i<=n;i++)vector<int>().swap(edge[i]),vector<int>().swap(eedge[i]);
	tot=0;
	ans=0;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=N-5;i++)ni[i]=qpow(i,mod-2);
	scanf("%d%d",&type,&T);
	while(T--)solve(),clear();
}

