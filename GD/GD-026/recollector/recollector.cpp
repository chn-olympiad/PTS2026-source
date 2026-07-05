#include<bits/stdc++.h>
#define Mp make_pair
#define eb emplace_back
#define il inline
#define fi first
#define se second
#define gc getchar
#define pc putchar
#define mems(x,y) memset(x,y,sizeof x)
#define rep(i,x,y) for(int i=x;i<=y;i++)
#define drep(i,x,y) for(int i=x;i>=y;i--)
#define go(i,u) for(int i=head[u];i;i=e[i].nxt)
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N=5e3+7,M=-1,inf=0x3f3f3f3f,mod=998244353;
const ll INF=1ll*inf*inf;
bool Mbe;
int n,m,siz[N],inv[N],dp[N][N],f[N][N],g[N],ans;
bool vis[N];
int tot,head[N];
struct node{
	int to,nxt;
}e[N<<1];
il void add(int u,int v){
	e[++tot]={v,head[u]},head[u]=tot;
}
il int Mod(int x,int y){
	return x+y>=mod?x+y-mod:x+y;
}
il int qpow(int x,int y){
	int r=1;
	while(y){
		if(y&1){
			r=1ll*r*x%mod;
		}
		x=1ll*x*x%mod,y>>=1;
	}
	return r;
}
void dfs(int u,int fa){
	siz[u]=1;
	f[u][0]=1;
	go(i,u){
		int v=e[i].to;
		if(v==fa){
			continue;
		}
		dfs(v,u),siz[u]+=siz[v];
		drep(i,siz[u],0){
			f[u][i]=0;
			rep(j,max(1,i-siz[u]+siz[v]),min(siz[v],i)){
				f[u][i]=Mod(f[u][i],1ll*f[u][i-j]*dp[v][j]%mod);
			}
		}
	}
	go(i,u){
		int v=e[i].to;
		if(v==fa){
			continue;
		}
		rep(i,0,siz[u]){
			vis[i]=g[i]=0;
		}
		rep(i,1,siz[u]){
			int t=f[u][i],p=-1;
			if(!t){
				continue;
			}
			rep(j,max(0,i-siz[u]+siz[v]),min(i,siz[v])){
				if(!dp[v][j]){
					continue;
				}
				if(!vis[i-j]&&p==-1){
					p=j;
				}else{
					t=Mod(t,mod-1ll*g[i-j]*dp[v][j]%mod);
				}
			}
			if(~p){
				g[i-p]=1ll*t*qpow(dp[v][p],mod-2)%mod;
				vis[i-p]=1;
			}
		}
		rep(i,1,siz[v]){
			if(!dp[v][i]){
				continue;
			}
			rep(j,0,siz[u]-siz[v]){
				if(!vis[j]){
					continue;
				}
				int t=1ll*dp[v][i]*g[j]%mod*i%mod*inv[i+j]%mod;
				dp[u][i+1]=Mod(dp[u][i+1],t);
				ans=Mod(ans,1ll*t*(siz[u]-siz[v]-1)%mod);
			}
		}
	}
	if(siz[u]==1){
		dp[u][1]=1;
	}
}
void ntym(){
	scanf("%d",&n),tot=ans=0;
	rep(i,1,n){
		inv[i]=i==1?1:1ll*inv[mod%i]*(mod-mod/i)%mod;
		head[i]=0;
		rep(j,0,n){
			dp[i][j]=f[i][j]=0;
		}
	}
	rep(i,1,n-1){
		int u,v;scanf("%d%d",&u,&v);
		add(u,v),add(v,u);
	}
	dfs(1,0);
	printf("%d\n",ans);
}
bool Med;
signed main(){
	cerr<<(&Mbe-&Med)/1048576.0<<'\n';
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int yh,t=1;
	scanf("%d%d",&yh,&t);
	while(t--){
		ntym();
	}
}
