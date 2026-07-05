#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5;
const int M=1e4+5;
const int mod=998244353;
int c,t,n,u,v,cnt,tot,ans,to[M],nxt[M],h[N],siz[N],inv[N],son[N],f[N][N],g[N],pr[N][N],sf[N][N];
vector<int> vf,vg,vp,vs;
void save(int u,int v){
	to[++cnt]=v;
	nxt[cnt]=h[u];
	h[u]=cnt;
}
void dfs(int u,int fa){
	for(int i=h[u];i;i=nxt[i]){
		if(to[i]==fa) continue;
		dfs(to[i],u);
	}
	tot=0;
	for(int i=h[u];i;i=nxt[i]){
		if(to[i]==fa) continue;
		son[++tot]=to[i];
	}
	if(!tot){
		siz[u]=f[u][1]=1;
		return;
	}
	for(int i=0;i<=tot+1;i++) for(int j=0;j<=n;j++) pr[i][j]=sf[i][j]=0;
	pr[0][0]=sf[tot+1][0]=1;
	siz[u]=1;
	for(int i=1;i<=tot;i++){
		for(int j=0;j<=siz[u];j++) if(pr[i-1][j]) for(int k=0;k<=siz[son[i]];k++) pr[i][j+k]=(pr[i][j+k]+1ll*pr[i-1][j]*f[son[i]][k]%mod)%mod;
		siz[u]+=siz[son[i]];
	}
	siz[u]=1;
	for(int i=tot;i>=1;i--){
		for(int j=0;j<=siz[u];j++) if(sf[i+1][j]) for(int k=0;k<=siz[son[i]];k++) sf[i][j+k]=(sf[i][j+k]+1ll*sf[i+1][j]*f[son[i]][k]%mod)%mod;
		siz[u]+=siz[son[i]];
	}
	for(int i=1;i<=tot;i++){
		for(int j=0;j<=siz[u];j++) g[j]=0;
		vf.clear();vg.clear();vp.clear();vs.clear();
		for(int j=0;j<=siz[u];j++) if(pr[i-1][j]>0) vp.push_back(j);
		for(int j=0;j<=siz[u];j++) if(sf[i+1][j]>0) vs.push_back(j);
		for(auto j:vp) for(auto k:vs) g[j+k]=(g[j+k]+1ll*pr[i-1][j]*sf[i+1][k]%mod)%mod;
		for(int j=0;j<=siz[u];j++) if(f[son[i]][j]>0) vf.push_back(j); 
		for(int j=0;j<=siz[u];j++) if(g[j]>0) vg.push_back(j);
		for(auto j:vf){
			for(auto k:vg){
				ans=(ans+1ll*siz[son[i]]*(1ll-1ll*j*inv[j+k]%mod+mod)%mod*f[son[i]][j]%mod*g[k]%mod)%mod;
				f[u][j+1]=(f[u][j+1]+1ll*j*inv[j+k]%mod*f[son[i]][j]%mod*g[k]%mod)%mod;
			}
		}
	}
}
void clear(){
	cnt=0;
	for(int i=1;i<=n;i++) h[i]=0;
	for(int i=1;i<=n;i++) for(int j=0;j<=n;j++) f[i][j]=0;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			save(u,v);
			save(v,u);
		}
		inv[0]=inv[1]=1;
		for(int i=2;i<=n;i++) inv[i]=(1ll*mod-mod/i)*inv[mod%i]%mod;
		ans=0;
		dfs(1,0);
		printf("%d\n",ans);
		clear();
	}
	return 0;
}
