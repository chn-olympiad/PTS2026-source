#include<bits/stdc++.h>
using namespace std;
//设f[u][i]表示u子树重链长度为i的概率
//假设最终u处重链长度总和为L，v链长为l，v作为重儿子的概率为l/L*f[v][l]*g[u][L-l]表示其他链长和为L-l
const int N=5010,mod=998244353;
int tid,T,n,f[N][N],g[N][N],tg[N],inv[N],sz[N],ans,len[N];
int tot,fi[N],ne[N<<1],to[N<<1];
void adde(int x,int y){
	to[++tot]=y;ne[tot]=fi[x];fi[x]=tot;
}
void add(int &x,int y){x+=y;if(x>=mod)x-=mod;}
int kpow(int t1,int t2){
	int res=1;
	while(t2){
		if(t2&1)res=1ll*res*t1%mod;
		t1=1ll*t1*t1%mod;t2>>=1;
	}
	return res;
}
void init(){
	memset(fi+1,0,n*sizeof(int));
	memset(ne+1,0,tot*sizeof(int));tot=0;
	scanf("%d",&n);
	for(int u,v,i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		adde(u,v);adde(v,u);
	}
}
void dfs(int u,int fa){
	sz[u]=g[u][0]=1;
	if(u>1&&!ne[fi[u]]){f[u][1]=len[u]=1;return;}
	len[u]=1e9;
	for(int tt=fi[u];tt;tt=ne[tt]){
		int v=to[tt];
		if(v==fa)continue;
		dfs(v,u);
		len[u]=min(len[u],len[v]+1);
		memset(tg,0,(sz[u]+sz[v])*sizeof(int));
		for(int i=0;i<sz[u];i++)
			for(int j=len[v];j<=sz[v];j++)
				add(tg[i+j],1ll*g[u][i]*f[v][j]%mod);
		sz[u]+=sz[v];
		memcpy(g[u],tg,sz[u]*sizeof(int));
	}
	memset(f[u]+1,0,sz[u]*sizeof(int));
	for(int tt=fi[u];tt;tt=ne[tt]){
		int v=to[tt];
		if(v==fa)continue;
		//撤销v的贡献
		for(int i=0;i<sz[u];i++)tg[i]=g[u][i];
		for(int iv=kpow(f[v][len[v]],mod-2),i=0;i<sz[u]-sz[v];i++){
			tg[i]=1ll*tg[i+len[v]]*iv%mod;
			for(int j=len[v]+1;j<=sz[v];j++)
				add(tg[i+j],mod-1ll*tg[i]*f[v][j]%mod);
		}
		int s=0;
		for(int l=len[v];l<=sz[v];l++)
			for(int i=0;i<sz[u]-sz[v];i++){
				int x=1ll*l*inv[l+i]%mod*f[v][l]%mod*tg[i]%mod;
				add(f[u][l+1],x);
				add(s,x);
			}
		add(ans,1ll*(mod+1-s)*sz[v]%mod);
	}
}
void work(){
	ans=0;dfs(1,0);
	printf("%d\n",ans);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[1]=1;
	for(int i=2;i<=5000;i++)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	scanf("%d%d",&tid,&T);
	while(T--){
		init();
		work();
	}
}