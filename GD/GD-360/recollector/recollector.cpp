#include<bits/stdc++.h>
#define il inline
#define mst(a,x) memset(a,x,sizeof a)
#define mcp(a,b) memcpy(a,b,sizeof a)
using namespace std;
const int N=5010,INF=0x3f3f3f3f,MOD=998244353;
int C;
int n,id,as[N],hd[N],sz[N],iv[N];
struct EDGE {
	int to,ne;
} e[N*2];
void add(int u,int v) {
	e[++id]={v,hd[u]},hd[u]=id;
}
int f[N][N],d[N],dp[N];
//u子树，len=i
il int vmod(int x) {return x>=MOD?x-MOD:x;}
il int vadd(int x,int y) {return vmod(x+y);}
il int vsub(int x,int y) {return vmod(x-y+MOD);}
il int vmul(int x,int y) {return 1ll*x*y%MOD;}
il void cadd(int &x,int y) {x=vmod(x+y);}
il void csub(int &x,int y) {x=vmod(x-y+MOD);}
il void cmul(int &x,int y) {x=1ll*x*y%MOD;}
int nm,uu,ps[N];
const int L=20;
int sg,g[N],h[N],gd[L][N];
void sol(int l,int r,int d) {
	if(l==r) {
		int v=ps[l];
		for(int i=0;i<=sg;i++) if(g[i]) for(int j=0;j<=dp[v];j++) {
			int vl=vmul(vmul(g[i],f[v][j]),vmul(j,iv[i+j]));
			cadd(as[v],vl),cadd(f[uu][j+1],vl);
		}
		return;
	}
	int sd=sg;
	for(int i=0;i<=sg;i++) gd[d][i]=g[i];
	int md=l+r>>1;
	for(int i=md+1;i<=r;i++) {
		int v=ps[i];
		for(int j=0;j<=sg+dp[v];j++) h[j]=0;
		for(int j=0;j<=sg;j++) if(g[j]) for(int k=1;k<=dp[v];k++) cadd(h[j+k],vmul(g[j],f[v][k]));
		sg+=dp[v];
		for(int j=0;j<=sg;j++) g[j]=h[j];
	}
	sol(l,md,d+1);
	for(int i=0;i<=sg;i++) g[i]=gd[d][i];
	sg=sd;
	for(int i=l;i<=md;i++) {
		int v=ps[i];
		for(int j=0;j<=sg+dp[v];j++) h[j]=0;
		for(int j=0;j<=sg;j++) if(g[j]) for(int k=1;k<=dp[v];k++) cadd(h[j+k],vmul(g[j],f[v][k]));
		sg+=dp[v];
		for(int j=0;j<=sg;j++) g[j]=h[j];
	}
	sol(md+1,r,d+1);
	for(int i=0;i<=sg;i++) g[i]=gd[d][i];
	sg=sd;
}
void dfs(int u,int fa) {
	sz[u]=dp[u]=1;
	int sm=0; 
	for(int i=hd[u],v;i;i=e[i].ne) if((v=e[i].to)!=fa) {
		d[v]=d[u]+1,dfs(v,u),sz[u]+=sz[v],dp[u]=max(dp[u],dp[v]+1);
		sm+=dp[v];
	}
	if(sz[u]==1) {
		f[u][1]=1;
		return;
	}
	nm=0;
	for(int i=hd[u],v;i;i=e[i].ne) if((v=e[i].to)!=fa) ps[++nm]=v;
//	printf("%d %d\n",u,nm);
//	for(int i=1;i<=nm;i++) printf("%d ",ps[i]);
//	puts("");
	sg=0,g[0]=1;
	uu=u,sol(1,nm,0);
}
void qwq() {
	scanf("%d",&n);
	id=0;
	for(int i=1;i<=n;i++) {
		hd[i]=sz[i]=as[i]=dp[i]=0;
		for(int j=1;j<=n;j++) f[i][j]=0;
	}
	for(int i=1,u,v;i<n;i++) scanf("%d%d",&u,&v),add(u,v),add(v,u);
	d[1]=0,dfs(1,0);
//	for(int u=1;u<=n;u++) {
//		printf("%d\n",u);
//		for(int i=1;i<=n;i++) printf("%d ",f[u][i]);
//		puts("");
//	}
	int sm=0;
	for(int i=1;i<=n;i++) sm+=d[i];
	for(int i=1;i<=n;i++) csub(sm,vmul(sz[i],as[i]));
	printf("%d\n",sm);
}
void init(int n) {
	iv[1]=1;
	for(int i=2;i<=n;i++) iv[i]=vmul(iv[MOD%i],MOD-MOD/i);
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int t=1;
	scanf("%d%d",&C,&t);
	init(N-10);
	while(t--) qwq();
}
/*
qwq
qwqwq
qwqwqwq

拆贡献，求每条边是重边的概率 


注意：不要//freopen和froepen！！！ 会见祖宗！！！ 
recallector

*/
