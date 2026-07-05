#include<set>
#include<map>
#include<ctime>
#include<cmath>
#include<queue>
#include<stack>
#include<vector>
#include<string>
#include<cstdio>
#include<bitset>
#include<cstring>
#include<cstdlib>
#include<numeric>
#include<iostream>
#include<algorithm>
using namespace std;
const int MAXN=5e3+10;
const int N=5e3;
const int INF=0x3f3f3f3f;
const long long LINF=0x3f3f3f3f3f3f3f3f;
const int mod=998244353;
inline int qpow(int x,int y){
	int res=1;
	while(y)
	{
		if(y&1){
			res=1ll*res*x%mod;
		}
		y>>=1;
		x=1ll*x*x%mod;
	}
	return res;
}
int n,ans=0;
int inv[MAXN];
basic_string <int> tr[MAXN];
inline void add_edge(int x,int y){
	tr[x].push_back(y);
}
int fat[MAXN],siz[MAXN];
int g[MAXN][MAXN];
void dfs(int x){
	siz[x]=1;
	if(tr[x].empty()){
		g[x][1]=1;
		return ;
	}
	for(int y:tr[x])
	{
		tr[y].erase(find(tr[y].begin(),tr[y].end(),x));
		fat[y]=x;
		dfs(y);
		siz[x]+=siz[y];
	}
	int m=(int)tr[x].size();
	static int pre[MAXN][MAXN],suf[MAXN][MAXN];
	static int P[MAXN],S[MAXN];
	pre[0][0]=1;
	pre[0][1]=0;
	P[0]=1;
	for(int k=1;k<=m;k++)
	{
		int y=tr[x][k-1];
		P[k]=P[k-1]+siz[y];
		memset(pre[k],0,sizeof(int)*(P[k]+1));
		for(int i=0;i<=P[k-1];i++)if(pre[k-1][i])
		{
			for(int j=0;j<=siz[y];j++)if(g[y][j])
			{
				pre[k][i+j]=(pre[k][i+j]+1ll*pre[k-1][i]*g[y][j])%mod;
			}
		}
	}
	suf[m+1][0]=1;
	suf[m+1][1]=0;
	S[m+1]=1;
	for(int k=m;k;k--)
	{
		int y=tr[x][k-1];
		S[k]=S[k+1]+siz[y];
		memset(suf[k],0,sizeof(int)*(S[k]+1));
		for(int i=0;i<=S[k+1];i++)if(suf[k+1][i])
		{
			for(int j=0;j<=siz[y];j++)if(g[y][j])
			{
				suf[k][i+j]=(suf[k][i+j]+1ll*suf[k+1][i]*g[y][j])%mod;
			}
		}
	}
	static int h[MAXN],H[MAXN];
	memcpy(h,pre[m],sizeof(int)*(siz[x]+1));
	for(int k=1;k<=m;k++)
	{
		int y=tr[x][k-1];
		int l=siz[x]*siz[y];
		int r=P[k-1]*S[k+1];
		memset(H,0,sizeof(int)*(siz[x]-siz[y]+1));
		if(l<=r){
			static int cpy[MAXN];
			memcpy(cpy,h,sizeof(int)*(siz[x]+1));
			int p=siz[y];
			while(!g[y][p])
			{
				p--;
			}
			const int V=qpow(g[y][p],mod-2);
			for(int i=siz[x]-p;~i;i--)
			{
				H[i]=1ll*h[i+p]*V%mod;
				if(H[i])for(int j=0;j<=siz[y];j++)if(g[y][j])
				{
					h[i+j]=(h[i+j]-1ll*H[i]*g[y][j])%mod;
					(h[i+j]<0)&&(h[i+j]+=mod);
				}
			}
			memcpy(h,cpy,sizeof(int)*(siz[x]+1));
		}
		else{
			for(int i=0;i<=P[k-1];i++)if(pre[k-1][i])
			{
				for(int j=0;j<=S[k+1];j++)if(suf[k+1][j])
				{
					H[i+j]=(H[i+j]+1ll*pre[k-1][i]*suf[k+1][j])%mod;
				}
			}
		}
		for(int j=0;j<=siz[y];j++)
		{
			const int val=1ll*j*g[y][j]%mod;
			if(val)for(int i=0;i<=siz[x]-siz[y];i++)if(H[i])
			{
				int cur=1ll*val*inv[i+j]%mod*H[i]%mod;
				g[x][j+1]+=cur;
				(g[x][j+1]>=mod)&&(g[x][j+1]-=mod);
				ans=(ans+1ll*cur*(siz[x]-siz[y]-1))%mod;
			}
		}
	}
}
inline void solve(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
	{
		tr[i].clear();
		memset(g[i],0,sizeof(int)*(n+1));
	}
	for(int i=1;i<n;i++)
	{
		int x,y;
		scanf("%d%d",&x,&y);
		add_edge(x,y);
		add_edge(y,x);
	}
	inv[1]=1;
	for(int i=2;i<=n;i++)
	{
		inv[i]=1ll*inv[mod%i]*(mod-mod/i)%mod;
	}
	ans=0;
	dfs(1);
	printf("%d\n",ans);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	#ifdef LOCAL
	atexit([]{fprintf(stderr,"%.3lfs\n",(double)clock()/CLOCKS_PER_SEC);});
	#endif
	int t;
	scanf("%*d%d",&t);
	while(t--)
	{
		solve();
	}
	return 0;
}