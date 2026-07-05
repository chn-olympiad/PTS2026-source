#include "bits/stdc++.h"
using namespace std;
typedef long long ll1;
#define pii pair<int,int>
#define mkp make_pair
#define fir first
#define sec second
#define popcnt __builtin_popcount
const int mod=998244353;
void add(int &x,int y){x=x+y<mod?x+y:x+y-mod;}
int add1(int x,int y){return x+y<mod?x+y:x+y-mod;}
void mul(int &x,int y){x=1ll*x*y%mod;}
int mul1(int x,int y){return 1ll*x*y%mod;}
int ksm(int x,ll1 y){int res=1;for(;y;y>>=1,mul(x,x))if(y&1)mul(res,x);return res;}
int inv(int x){return ksm(x,mod-2);}
const int N=5005;
int fac[N],ifac[N];
int binom(int x,int y){
	if(x<0||y<0||x<y)return 0;
	return mul1(fac[x],mul1(ifac[y],ifac[x-y]));
}
int iv(int x){return mul1(ifac[x],fac[x-1]);}
vector<int>e[N];
int sz[N],fa[N],d[N],mxd[N];
void dfs1(int u,int Fa,int D){
	fa[u]=Fa,sz[u]=1,mxd[u]=d[u]=D;
	for(auto v:e[u])if(v!=Fa){
		dfs1(v,u,D+1),sz[u]+=sz[v],mxd[u]=max(mxd[u],mxd[v]);
	}
}
int f[N][N],g[N][N],h[N][N],tmp[N];
int Ans=0;
int pre[N],nxt[N];
int psm[N],nsm[N];
void dfs(int u){
	for(auto v:e[u])if(v!=fa[u])dfs(v);
	for(int i=0;i<=sz[u];i++)f[u][i]=0;
	if(sz[u]==1){f[u][1]=1;return;}
	int sm,lst;

	sm=0,lst=0;
	psm[0]=0;
	for(auto v:e[u])if(v!=fa[u]){
		pre[v]=lst;
		// int sv=sz[v];
		int sv=mxd[v]-d[u];
		for(int i=0;i<=sm+sv;i++)g[v][i]=0;
		for(int i=0;i<=sm;i++)for(int j=1;j<=sv;j++){
			add(g[v][i+j],mul1(g[lst][i],f[v][j]));
		}
		sm+=sv,psm[v]=sm,lst=v;
	}

	reverse(e[u].begin(),e[u].end());
	sm=0,lst=0;
	nsm[0]=0;
	for(auto v:e[u])if(v!=fa[u]){
		nxt[v]=lst;
		// int sv=sz[v];
		int sv=mxd[v]-d[u];
		for(int i=0;i<=sm+sv;i++)h[v][i]=0;
		for(int i=0;i<=sm;i++)for(int j=1;j<=sv;j++){
			add(h[v][i+j],mul1(h[lst][i],f[v][j]));
		}
		sm+=sv,nsm[v]=sm,lst=v;
	}
	reverse(e[u].begin(),e[u].end());

	for(auto v:e[u])if(v!=fa[u]){
		int pr=pre[v],nx=nxt[v];
		sm=psm[pr]+nsm[nx];
		for(int i=0;i<=sm;i++)
			tmp[i]=0;

		for(int i=0;i<=psm[pr];i++)
		for(int j=0;j<=nsm[nx];j++){
			add(tmp[i+j],mul1(g[pr][i],h[nx][j]));
		}
		// int sv=sz[v];
		int sv=mxd[v]-d[u];
		for(int i=0;i<=sm;i++)
		for(int j=1;j<=sv;j++){
			int P=mul1(j,iv(i+j)),P1=mul1(i,iv(i+j));
			mul(P,mul1(tmp[i],f[v][j])),mul(P1,mul1(tmp[i],f[v][j]));
			add(f[u][j+1],P);
			add(Ans,mul1(sz[v],P1));
		}
	}
}
int n;
void work(){
	scanf("%d",&n),Ans=0;
	for(int i=1;i<=n;i++)e[i].clear();
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	g[0][0]=h[0][0]=1;
	dfs1(1,0,0),dfs(1);
	printf("%d\n",Ans);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	fac[0]=ifac[0]=1;
	for(int i=1;i<=5000;i++)fac[i]=mul1(fac[i-1],i);
	ifac[5000]=inv(fac[5000]);
	for(int i=4999;i;i--)ifac[i]=mul1(ifac[i+1],i+1);
	int T=0,CT=0;
	scanf("%d%d",&CT,&T);
	while(T--)work();
	return 0;
}
//拆贡献，转化为：
/*
对于节点 u，其父边为轻边的概率 P(u)*sz[u]
则考虑：直接暴力 DP 出所有相关状态概率
f[u][len] u 为根时子树内重链长度为 len 的概率
明显地，各个树贡献独立
先做背包再做逆
*/