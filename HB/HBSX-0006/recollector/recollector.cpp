#include<bits/stdc++.h>
using namespace std;
const int N=5005,mod=998244353;vector<int>e[N];
int T,n,ans,siz[N],len[N],dp[N][N],pre[N][N],suf[N][N],presiz[N],sufsiz[N],f[N],inv[N+N];
inline bool cmp(int u,int v){return len[u]>len[v];}
inline void dfs(int u,int fa) {
	vector<int>son;siz[u]=1;len[u]=1;
	for(int v:e[u]) {
		if(v==fa)continue;dfs(v,u);
		son.push_back(v);siz[u]+=siz[v];
		len[u]=max(len[u],len[v]+1);
	}
	memset(dp[u],0x00,sizeof(dp[u]));
	if(son.empty()){dp[u][1]=1;return;}
	sort(son.begin(),son.end(),cmp);
	for(int i=0;i<=son.size();i++) {
		memset(pre[i],0x00,sizeof(pre[i]));
	}
	pre[0][0]=1;presiz[0]=0;
	for(int x=1;x<=son.size();x++) {
		int v=son[x-1];
		for(int i=0;i<=len[v];i++)
			for(int j=0;j<=presiz[x-1];j++)
				pre[x][i+j]=(pre[x][i+j]+1ll*dp[v][i]*pre[x-1][j])%mod;
		presiz[x]=presiz[x-1]+len[v];
	}
	for(int i=1;i<=son.size()+1;i++) {
		memset(suf[i],0x00,sizeof(suf[i]));
	}
	suf[son.size()+1][0]=1;sufsiz[son.size()+1]=0;
	for(int x=son.size();x>=1;x--) {
		int v=son[x-1];
		for(int i=0;i<=len[v];i++)
			for(int j=0;j<=sufsiz[x+1];j++)
				suf[x][i+j]=(suf[x][i+j]+1ll*dp[v][i]*suf[x+1][j])%mod;
		sufsiz[x]=sufsiz[x+1]+len[v];
	}
	for(int x=1;x<=son.size();x++) {
		int v=son[x-1];memset(f,0x00,sizeof(f));
		for(int i=0;i<=presiz[x-1];i++)
			if(pre[x-1][i])
				for(int j=0;j<=sufsiz[x+1];j++)
					f[i+j]=(f[i+j]+1ll*pre[x-1][i]*suf[x+1][j])%mod;
		for(int i=0;i<=len[v];i++)
			for(int j=0;j<=presiz[x-1]+sufsiz[x+1];j++) {
				int p=1ll*dp[v][i]*f[j]%mod*i%mod*inv[i+j]%mod;
				dp[u][i+1]=(dp[u][i+1]+p)%mod;ans=(ans+1ll*p*(siz[u]-siz[v]-1))%mod;
			}
	}
	return;
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[0]=inv[1]=1;
	for(int i=2;i<N+N;i++)
		inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	scanf("%*d %d",&T);
	for(;T--;) {
		scanf("%d",&n);
		for(int i=1,u,v;i<n;i++) {
			scanf("%d %d",&u,&v);
			e[u].push_back(v);e[v].push_back(u);
		}
		ans=0;dfs(1,0);printf("%d\n",ans);
		for(int i=1;i<=n;i++)e[i].clear();
	}
	return 0;
}
