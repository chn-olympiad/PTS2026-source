//when you use vector or deque.jpg 
//by OldDriverTree
#include<bits/stdc++.h>
#define range(vec) vec.begin(),vec.end() 
#define P pair<int,int>
#define int long long
#define mid (l+r>>1)
using namespace std;
const int N=5001,mod=998244353;
int n,m,ans,siz[N],inv[N];
int d[N],son[N],f[N][N];
int g[N],t[N],tmp[N];
vector<int> G[N];

int read() {
	int x=0; bool f=true; char c=0;
	while (!isdigit(c) ) f&=(c!='-'),c=getchar();
	while (isdigit(c) ) x=x*10+(c&15),c=getchar();
	return f?x:-x;	
}
void add(int &x,int y) { (x+=y)>=mod&&(x-=mod); }
int power(int a,int b=mod-2)
{
	int res=1;
	while (b) {
		if (b&1) res=res*a%mod;
		a=a*a%mod,b>>=1;
	}
	return res;
}
void dfs1(int u)
{
	d[u]=siz[u]=1,son[u]=0;
	for (int v:G[u]) {
		G[v].erase(find(range(G[v]),u) );
		dfs1(v),siz[u]+=siz[v],d[u]=max(d[u],d[v]+1ll);
		if (d[v]>d[son[u] ]) son[u]=v;
	}
	for (int i=0;i<=d[u];i++) f[u][i]=0;
}
void dfs2(int u)
{
	if (!son[u]) return f[u][1]=1,void(); 
	for (int v:G[u]) dfs2(v); g[0]=1;
	int sum=0;
	for (int v:G[u]) if (v^son[u])
	{
		for (int i=0;i<=sum;i++)
			for (int j=1;j<=d[v];j++)
				(t[i+j]+=g[i]*f[v][j])%=mod;
		
		sum+=d[v];
		for (int i=0;i<=sum;i++)
		g[i]=t[i],t[i]=0;
	}
	int qaq=0;
	for (int i=1;i<=d[son[u] ];i++)
		for (int j=0;j<=sum;j++) {
			(t[i+j]+=f[son[u] ][i]*g[j])%=mod;
			int val=f[son[u] ][i]*g[j]%mod*i%mod*inv[i+j]%mod;
			add(qaq,val),add(f[u][i+1],val);
		}
	(ans+=(mod+1-qaq)*siz[son[u] ])%=mod,sum+=d[son[u] ];
	for (int i=0;i<=sum;i++) g[i]=t[i],t[i]=0;
	for (int v:G[u]) if (v^son[u])
	{
		int val=power(f[v][d[v] ]),cur=f[v][d[v] ]; qaq=0;
		for (int i=1;i<=d[v];i++) f[v][i]=f[v][i]*val%mod;
		for (int i=0;i<=sum;i++) t[i]=g[i];
		for (int i=sum-d[v];~i;i--) {
			tmp[i]=t[i+d[v] ]*val%mod;
			for (int j=1;j<=d[v];j++)
			(t[i+j]+=mod-t[i+d[v] ]*f[v][j]%mod)%=mod;
		}
		for (int i=1;i<=d[v];i++) f[v][i]=f[v][i]*cur%mod;
		for (int i=0;i<=sum-d[v];i++)
			for (int j=1;j<=d[v];j++) {
				val=tmp[i]*f[v][j]%mod*j%mod*inv[i+j]%mod;
				add(qaq,val),add(f[u][j+1],val);
			}
		(ans+=(mod+1-qaq)*siz[v])%=mod;
		for (int i=0;i<d[v];i++) t[i]=0;
	}
	for (int i=0;i<=sum;i++) g[i]=0;
}
main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	read(),inv[1]=1;
	for (int i=2;i<N;i++)
	inv[i]=inv[mod%i]*(mod-mod/i)%mod;
	int T=read();
	while (T--)
	{
		n=read();
		for (int i=1;i<n;i++) {
			int x=read(),y=read();
			G[x].push_back(y),G[y].push_back(x);
		}
		dfs1(1),dfs2(1);
		printf("%lld\n",ans),ans=0;
		for (int i=1;i<=n;i++) G[i].clear();
	}
	return 0;
}
/*
拆贡献，即求 sum (1-P(x为重边) )*siz_x
设 f[u][x] 表示考虑 u子树，u所在重链长度为 x 的概率 
如何求 f？ 
考虑长链剖分，对重儿子求概率是简单的 
如何求轻儿子？注意到我们能做除法 
显然我们需要对所有 f[v][x] 求他是重边的概率，因为统计答案需要 
我会 O(n^2log n)，即直接卷积， 
9:48 过掉了所有大样例 0.36s
*/
