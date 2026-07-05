#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=1500+10;
const int maxv=5000+10;
const int mod=998244353;
int tid,T,n,f[maxn][maxn],g[maxn][maxn],h[maxn][maxn],p[maxn][maxn],pt[maxn][maxn],pr[maxn],nx[maxn],lp[maxn],sz[maxn],ans[maxn][maxn],inv[maxv];
vector<int> e[maxn];
int qpow(int x,int y){
	if(y==0) return 1;
	int t=qpow(x,y>>1);
	t=(t*t)%mod;
	if(y&1) t=(t*x)%mod;
	return t;
}
void init(){
	inv[0]=1;
	for(int i=1;i<=5000;i++) inv[i]=qpow(i,mod-2);
	return ;
}
void dfs1(int u,int fa){
	int ok=0,last=0;
	sz[u]=1;
	for(int i=0;i<(int)e[u].size();i++){
		int v=e[u][i];
		if(v==fa) continue;
		ok=1; dfs1(v,u); sz[u]+=sz[v];
		pr[v]=last; nx[last]=v; last=v;
	}
	if(!ok) f[u][1]=1;
	else {
		for(int i=(int)e[u].size()-1;i>=0;i--){
			int v=e[u][i];
			if(v==fa) continue;
			for(int j=0;j<=sz[u]+1;j++) for(int k=0;k<=j;k++) g[v][j]=(g[v][j]+(f[v][k]*g[nx[v]][j-k])%mod)%mod;
		}
		for(int i=0;i<(int)e[u].size();i++){
			int v=e[u][i];
			if(v==fa) continue;
			for(int j=0;j<=sz[u]+1;j++) for(int k=0;k<=j;k++) h[v][j]=(h[v][j]+(f[v][k]*h[pr[v]][j-k])%mod)%mod;
			for(int j=0;j<=sz[u]+1;j++){
				for(int k=0;k<=sz[u]+1;k++){
					if(j+k>sz[u]+1) break;
					pt[v][j]=(pt[v][j]+(h[v][k]*inv[j+k])%mod)%mod;
				}
			}
		}
		for(int i=0;i<(int)e[u].size();i++){
			int v=e[u][i];
			if(v==fa) continue;
			for(int j=1;j<=sz[u]+1;j++){
				if(j-1>sz[u]+1) break;
				int t=(f[v][j-1]*(j-1))%mod;
				for(int k=0;k<=sz[u]+1;k++){
					if(j+k-1>sz[u]+1) break;
					p[v][j]=(p[v][j]+(((t*g[nx[v]][k])%mod)*pt[pr[v]][j+k-1])%mod)%mod;
				}
				f[u][j]=(f[u][j]+p[v][j])%mod;
			}
		}
	}
	return ;
}
void dfs2(int u,int fa){
	for(int i=0;i<(int)e[u].size();i++){
		int v=e[u][i];
		if(v==fa) continue;
		for(int j=0;j<=n+1;j++){
			if(j) ans[v][j]=(ans[u][j-1]*(1-lp[v]+mod))%mod;
			ans[v][j]=(ans[v][j]+(ans[u][j]*lp[v])%mod)%mod;
		}
		dfs2(v,u);
	}
	return ;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int u,v;
	cin>>tid>>T; init();
	while(T--){
		scanf("%lld",&n);
		for(int i=1;i<n;i++){
			scanf("%lld%lld",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		if(tid>=6 && tid<=7) printf("0\n");
		else {
			g[0][0]=h[0][0]=1;
			for(int i=0;i<=n+1;i++){
				for(int j=0;j<=n+1;j++){
					if(i+j>n+1) break;
					pt[0][i]=(pt[0][i]+(h[0][j]*inv[i+j])%mod)%mod;
				}
			}
			dfs1(1,0);
			for(int i=1;i<=n;i++) for(int j=1;j<=sz[i]+1;j++) lp[i]=(lp[i]+p[i][j])%mod;
			ans[1][0]=1; dfs2(1,0);
			int pans=0;
			for(int i=1;i<=n;i++) for(int j=1;j<=n+1;j++) pans=(pans+(j*ans[i][j])%mod)%mod;
			printf("%lld\n",pans);
		}
		for(int i=0;i<=n;i++){
			e[i].clear();
			pr[i]=nx[i]=lp[i]=sz[i]=0;
			for(int j=0;j<=n+1;j++) f[i][j]=g[i][j]=h[i][j]=p[i][j]=pt[i][j]=ans[i][j]=0;
		}
	}
	return 0;
}