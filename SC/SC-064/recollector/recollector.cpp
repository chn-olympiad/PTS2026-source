#include<bits/stdc++.h>
using namespace std;
const int maxn=5e3+10,Mod=998244353;
int c,t,n,ans;
int mp[maxn],dep[maxn],mdep[maxn],siz[maxn],p[maxn],l[maxn][maxn],g[2][maxn],l2[maxn][maxn];
vector<int>e[maxn];
int add(int x,int y) {return x+y>=Mod?x+y-Mod:x+y;}
int fadd(int x,int y) {return x>=y?x-y:x-y+Mod;}
int qpow(int x,int y)
{
	int ret=1;
	while(y)
	{
		if(y&1) ret=1ll*ret*x%Mod;
		x=1ll*x*x%Mod;
		y>>=1;
	}
	return ret;
}
int read()
{
	int ret=0,w=1;char ch;
	while(ch<'0'||ch>'9') {if(ch=='-') w=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') {ret=(ret<<3)+(ret<<1)+(ch^48);ch=getchar();}
	return ret*w;
}
void pre_all()
{
	for(int i=1;i<maxn;i++) mp[i]=qpow(i,Mod-2);
}
void inpu()
{
	int u,v;
	n=read();
	for(int i=1;i<=n;i++) e[i].clear(),siz[i]=dep[i]=mdep[i]=p[i]=0;
	dep[1]=1;
	for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) l[i][j]=0,l2[i][j]=0;
	for(int i=1;i<n;i++)
	{
		u=read(),v=read();
		e[u].push_back(v),e[v].push_back(u);
	}
}
void dfs(int u,int fa)
{
	siz[u]=1,mdep[u]=dep[u];
	for(int to:e[u]) if(to!=fa)
	{
		dep[to]=dep[u]+1;
		dfs(to,u);
		mdep[u]=max(mdep[u],mdep[to]),siz[u]+=siz[to];
	}
	if(mdep[u]==dep[u]) l[u][1]=1;
	else
	{
		int ma=siz[u];
		for(int poin:e[u]) if(fa!=poin)
		{
			g[0][0]=1,g[1][0]=0;
			int the=0,nex=1,now=0;
			for(int i=1;i<=ma;i++) g[the][i]=g[nex][i]=0;
			for(int to:e[u]) if(to!=poin&&to!=fa)
			{
				for(int j=0;j<=now+siz[to];j++) g[nex][j]=0;
				for(int j=0;j<=now;j++) if(g[the][j])
					for(int k=0;k<=siz[to];k++) if(l[to][k])
						g[nex][j+k]=add(g[nex][j+k],1ll*g[the][j]*l[to][k]%Mod);
				the^=1,nex^=1,now+=siz[to];
			}
			for(int i=0;i<=now;i++) if(g[the][i])
				for(int j=0;j<=siz[poin];j++) if(l[poin][j])
				{
					p[poin]=add(p[poin],1ll*g[the][i]*l[poin][j]%Mod*j%Mod*mp[i+j]%Mod);
					l2[poin][j]=add(l2[poin][j],1ll*g[the][i]*l[poin][j]%Mod*j%Mod*mp[i+j]%Mod);
				}
	//		printf("u=%d g[1]=%d\n",u,g[the][1]);
		}
		int tes=0;
		for(int to:e[u]) if(to!=fa) tes=add(tes,p[to]);
//		if(tes!=1) exit(0);
		//printf("tes[%d]=%d\n",u,tes);
		for(int to:e[u]) if(to!=fa) for(int i=0;i<=siz[to];i++) l[u][i+1]=add(l[u][i+1],l2[to][i]);
	}
//printf("dep[%d]=%d mdep[%d]=%d siz[%d]=%d\n",u,dep[u],u,mdep[u],u,siz[u]);
//	for(int i=0;i<=n;i++) printf("l[%d][%d]=%d ",u,i,l[u][i]);
//	printf("\n");
}
void cal()
{
	ans=0;
//	for(int i=1;i<=n;i++) printf("p[%d]=%d\n",i,p[i]);
	for(int i=2;i<=n;i++) ans=add(ans,1ll*siz[i]*fadd(1,p[i])%Mod);
}
void solve()
{
	inpu();
	dfs(1,1);
	cal();
	printf("%d\n",ans);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(),t=read();
	pre_all();
	while(t--) solve();
	return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

0 1
7
1 2
1 3
1 4
1 5
5 6
2 7
*/