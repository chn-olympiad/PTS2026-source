#include<bits/stdc++.h>
using namespace std;
int _,CASE;

namespace SOLVE{
const int maxn=5e3+15;
#define MOD 998244353
#define ll long long
#define ull unsigned ll
int n,inv[maxn*2];
void init(){
	inv[1]=1; for(int i=2;i<maxn*2;++i)inv[i]=MOD-1ll*MOD/i*inv[MOD%i]%MOD;
}
inline int qpow(int b,int k){
	if(b<maxn*2)return inv[b];
	int a=1;for(;k;k>>=1,b=(ull)1*b*b%MOD)if(k&1)a=(ull)1*a*b%MOD;return a;
}
vector<int> G[maxn];
int f[maxn][maxn],g[maxn][maxn],h[maxn][maxn],F[maxn],sz[maxn],res,dep[maxn];
int tmp[4][maxn],m[4];
void dfs(int u,int fa){
	res=(res+dep[u])%MOD;
	int t=0;
	vector<int> b(G[u].size()+(!fa),0);
	for(int v:G[u]){
		if(v==fa)continue;
		dep[v]=dep[u]+1;
		dfs(v,u);
		b[++t]=v;
	}
//	for(int i=1;i<=t;++i)printf("%d ",b[i]);puts("");
	sz[u]=0;
	for(int j=0;j<=n;++j)g[0][j]=0;
	g[0][0]=1;
	for(int i=1;i<=t;++i){
		for(int j=0;j<=n;++j)g[i][j]=0;
		for(int x=0;x<=sz[u]+sz[b[i]];++x){
			for(int y=max(0,x-sz[u]);y<=min(x,sz[b[i]]);++y){
				g[i][x]=((ull)1*g[i][x]+(ull)1*g[i-1][x-y]*f[b[i]][y])%MOD;
//				if(g[i][x])printf("g %d %d %d\n",i,b[i],x);
			}
		}
		sz[u]+=sz[b[i]];
	}
	sz[u]=0;
	for(int j=0;j<=n;++j)h[t+1][j]=0;
	h[t+1][0]=1;
	for(int i=t;i>=1;--i){
		for(int j=0;j<=n;++j)h[i][j]=0;
		for(int x=0;x<=sz[u]+sz[b[i]];++x){
			for(int y=max(0,x-sz[u]);y<=min(x,sz[b[i]]);++y){
				h[i][x]=((ull)1*h[i][x]+(ull)1*h[i+1][x-y]*f[b[i]][y])%MOD;
//				if(h[i][x])printf("h %d %d %d\n",i,b[i],x);
			}
		}
		sz[u]+=sz[b[i]];
	}
	for(int i=1;i<=t;++i){
		m[0]=m[1]=0;
		for(int j=0;j<=n;++j)if(g[i-1][j])tmp[0][++m[0]]=j;
		for(int j=0;j<=n;++j)if(h[i+1][j])tmp[1][++m[1]]=j;
		for(int x=1;x<=m[0];++x){
			for(int y=1;y<=m[1];++y){
				F[tmp[0][x]+tmp[1][y]]=((ull)1*F[tmp[0][x]+tmp[1][y]]+(ull)1*g[i-1][tmp[0][x]]*h[i+1][tmp[1][y]])%MOD;
			}
		}
		m[2]=m[3]=0;
		for(int x=0;x<=n;++x)if(f[b[i]][x])tmp[2][++m[2]]=x;
		for(int x=0;x<=n;++x)if(F[x])tmp[3][++m[3]]=x;
//		for(int k=0;k<4;++k){printf("tmp %d: ",k);for(int i=1;i<=m[k];++i)printf("%d ",tmp[k][i]);puts("");}
		for(int x=1;x<=m[2];++x){
			for(int y=1;y<=m[3];++y){
				int w=(ull)1*f[b[i]][tmp[2][x]]*tmp[2][x]%MOD*qpow(tmp[2][x]+tmp[3][y],MOD-2)%MOD*F[tmp[3][y]]%MOD;
				(f[u][tmp[2][x]+1]+=w)%=MOD;
				res=(res-(ull)1*sz[b[i]]*w%MOD+MOD)%MOD;
			}
		}
		for(int x=1;x<=m[0];++x){
			for(int y=1;y<=m[1];++y){
				F[tmp[0][x]+tmp[1][y]]=0;
			}
		}
	}
	++sz[u];
	if(!t)f[u][1]=1;
//	for(int i=1;i<=n;++i)if(f[u][i])printf("> %d %d %d\n",u,i,f[u][i]);
}
void main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		for(int j=0;j<=n;++j)f[i][j]=g[i][j]=h[i][j]=0;
		G[i].clear();
	}res=0;
	for(int i=1,u,v;i<n;++i){
		scanf("%d%d",&u,&v);
		G[u].push_back(v);
		G[v].push_back(u);
	}
	dfs(1,0);
	printf("%d\n",res);
}
}



int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	freopen("D:\\day1\\recollector\\recollector5.in","r",stdin);
//	freopen("D:\\day1\\recollector\\recollector.out","w",stdout);
	SOLVE::init();
	scanf("%*d%d",&_);
	while(++CASE<=_){
		SOLVE::main();
	}
}
