#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010,mod=998244353;
bool Mst;
int tid,t;
int n;
vector<int> e[N];
signed f[N][N];
int siz[N];
int inv[N];

int qpow(int x,int k)
{
	int res=1;
	while(k)
	{
		if(k&1) res=res*x%mod;
		x=x*x%mod,k>>=1;
	}
	return res;
}

int mo(int x)
{
	return x>=mod?x-mod:x;
}

int lens,son[N];
int psiz[N],ssiz[N];
int mxd[N];
signed pre[N][N];
signed suf[N][N];
int pos[N],pos1[N],lenp,lenp1;
int g[N],ans;
__int128 g1[N];
void dfs(int x,int fa)
{
	siz[x]=1;
	mxd[x]=1;
	for(int i:e[x])
	{
		if(i!=fa)
		{
			dfs(i,x);
			siz[x]+=siz[i];
			mxd[x]=max(mxd[x],mxd[i]+1);
		}
	}
	lens=0;
	for(int i:e[x])
	{
		if(i!=fa)
		{
			son[++lens]=i;
		}
	}
	if(!lens)
	{
		f[x][1]=1;
		return;
	}
	psiz[0]=0;
	pre[0][0]=1;
	for(int i=1;i<=lens;i++)
	{
		psiz[i]=psiz[i-1]+mxd[son[i]];
		for(int j=0;j<=psiz[i];j++)
		{
			pre[i][j]=0;
		}
		int u=son[i]; 
		for(int j=0;j<=psiz[i-1];j++)
		{
			for(int k=0;k<=mxd[son[i]];k++)
			{
				pre[i][j+k]=mo(pre[i][j+k]+1ll*pre[i-1][j]*f[u][k]%mod);
			}
		}
	}
	ssiz[lens+1]=0;
	suf[lens+1][0]=1;
	for(int i=lens;i;i--)
	{
		ssiz[i]=ssiz[i+1]+mxd[son[i]];
		for(int j=0;j<=ssiz[i];j++)
		{
			suf[i][j]=0;
		}
		int u=son[i];
		for(int j=0;j<=ssiz[i+1];j++)
		{
			for(int k=0;k<=mxd[u];k++)
			{
				suf[i][j+k]=mo(suf[i][j+k]+1ll*suf[i+1][j]*f[u][k]%mod);
			}
		}
	}
	for(int i=0;i<=mxd[x];i++) f[x][i]=0;
	for(int i=1;i<=lens;i++)
	{
//		if(i%100==0) cerr<<x<<" "<<lens<<" "<<i<<"\n";
		int s1=psiz[i-1]+ssiz[i+1],u=son[i];
		for(int j=0;j<=s1;j++) g1[j]=0;
		lenp=lenp1=0;
		for(int j=0;j<=psiz[i-1];j++)
		{
			if(pre[i-1][j]) pos[++lenp]=j;
		}
		for(int k=0;k<=ssiz[i+1];k++)
		{
			if(suf[i+1][k]) pos1[++lenp1]=k;
		}
		for(int j=1;j<=lenp;j++)
		{
			for(int k=1;k<=lenp1;k++)
			{
				g1[pos[j]+pos1[k]]=g1[pos[j]+pos1[k]]+1ll*pre[i-1][pos[j]]*suf[i+1][pos1[k]];
			}
		}
		for(int j=0;j<=s1;j++) g[j]=g1[j]%mod;
//		for(int j=0;j<=psiz[i-1];j++)
//		{
//			for(int k=0;k<=ssiz[i+1];k++)
//			{
//				g[j+k]=mo(g[j+k]+1ll*pre[i-1][j]*suf[i+1][k]%mod);
//			}
//		}
		int sp=0;
		for(int j=0;j<=mxd[u];j++)
		{
			int p=0;
			for(int k=0;k<=s1;k++)
			{
				p=mo(p+1ll*g[k]*inv[j+k]%mod);
			}
			p=1ll*p*j%mod;
			if(f[u][j])sp=mo(sp+1ll*p*f[u][j]%mod);
			f[x][j+1]=mo(f[x][j+1]+1ll*p*f[u][j]%mod);
		}
		sp=mo(mod+1-sp);
		ans=mo(ans+1ll*sp*siz[u]%mod);
	}
//	cerr<<x<<"\n";
//	for(int i=1;i<=mxd[x];i++)
//	{
//		cerr<<f[x][i]<<" ";
//	}
//	cerr<<"\n";
}

bool Med;
signed main()
{
//	cerr<<"Memory used: "<<(&Med-&Mst)/1048576.0<<"\n";
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	bool DBG=1;
	cin>>tid>>t;
	while(t--)
	{
		cin>>n;
		inv[0]=1;
		for(int i=1;i<=n;i++)
		{
			e[i].clear();
			inv[i]=qpow(i,mod-2);
		}
		for(int i=1;i<n;i++)
		{
			int x,y;
//			if(DBG)
//			{
//				y=i+1;
//				if(i%4==1) x=1;
//				if(i%4==2) x=i;
//				if(i%4==3) x=i-1;
//				if(i%4==0) x=i;
//			}
//			else
			cin>>x>>y;
			e[x].push_back(y);
			e[y].push_back(x);
		}
		ans=0;
		dfs(1,1);
		cout<<ans<<"\n";
	}
}
/*
O(n^3) 9:04-9:33
大样例全过。
准备对拍…… 
O((n/4)^3) -10:00
g++ recollector.cpp -o recollector
./recollector
*/
