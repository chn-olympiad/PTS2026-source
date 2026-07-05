#include<bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
const int N=5005,p=998244353;
int c,t,n,ans,s[N],l[N],F[N][N],G[N][N],pre[N][N],suf[N][N],P[N],inv[N],siz[N],tps[N],tpl[N],tss[N],tsl[N];
vector<int> g[N];
void add(int &x,int y){x+=y;if(x>=p)x-=p;}
void dfs(int u,int f){
	siz[u]=1,s[u]=n,l[u]=0;
	if(f&&g[u].size()==1){s[u]=l[u]=F[u][1]=1;return;}
	int ss=0,sl=0;
	for(int v:g[u])
		if(v!=f)
			dfs(v,u),s[u]=min(s[u],s[v]+1),l[u]=max(l[u],l[v]+1),ss+=s[v],sl+=l[v],siz[u]+=siz[v];
	for(int i=s[u];i<=l[u];i++)F[u][i]=0;
	tps[0]=tpl[0]=0,pre[0][0]=1;
	for(int i=0;i<(int)g[u].size();i++){
		int v=g[u][i];
		if(v==f){
			for(int j=tps[i];j<=tpl[i];j++)pre[i+1][j]=pre[i][j];
			tps[i+1]=tps[i],tpl[i+1]=tpl[i];
			continue;
		}
		for(int j=s[v];j<=l[v];j++)
			for(int k=tps[i];k<=tpl[i];k++)
				add(pre[i+1][j+k],F[v][j]*pre[i][k]%p);
		tps[i+1]=tps[i]+s[v],tpl[i+1]=tpl[i]+l[v];
	}
	tss[g[u].size()+1]=tsl[g[u].size()+1]=0;suf[g[u].size()+1][0]=1;
	for(int i=g[u].size()-1;i>=0;i--){
		int v=g[u][i];
		if(v==f){
			for(int j=tss[i+2];j<=tsl[i+2];j++)suf[i+1][j]=suf[i+2][j];
			tss[i+1]=tss[i+2],tsl[i+1]=tsl[i+2];
			continue;
		}
		for(int j=s[v];j<=l[v];j++)
			for(int k=tss[i+2];k<=tsl[i+2];k++)
				add(suf[i+1][j+k],F[v][j]*suf[i+2][k]%p);
		tss[i+1]=tss[i+2]+s[v],tsl[i+1]=tsl[i+2]+l[v];
	}
	for(int i=0;i<(int)g[u].size();i++)if(g[u][i]!=f)
		for(int j=tps[i];j<=tpl[i];j++)
			for(int k=tss[i+2];k<=tsl[i+2];k++)
				add(G[g[u][i]][j+k],pre[i][j]*suf[i+2][k]%p);
 	for(int i=0;i<(int)g[u].size();i++)for(int j=tps[i+1];j<=tpl[i+1];j++)pre[i+1][j]=0;
 	for(int i=0;i<(int)g[u].size();i++)for(int j=tss[i+1];j<=tsl[i+1];j++)suf[i+1][j]=0;
	for(int v:g[u])if(v!=f){
		for(int i=s[v];i<=l[v];i++){
			int sum=0;
			for(int j=ss-s[v];j<=sl-l[v];j++)add(sum,i*inv[i+j]%p*G[v][j]%p);
			sum=sum*F[v][i]%p,add(F[u][i+1],sum),add(P[v],sum);
		}
		add(ans,(1-P[v]+p)%p*siz[v]%p);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	n=5e3,inv[0]=inv[1]=1;
	for(int i=2;i<=n;i++)inv[i]=inv[p%i]*(p-p/i)%p;
	scanf("%lld%lld",&c,&t);
	while(t--){
		scanf("%lld",&n);
		for(int i=1;i<n;i++){
			int u,v;
			scanf("%lld%lld",&u,&v);
			g[u].pb(v),g[v].pb(u);
		}
		dfs(1,0),printf("%lld\n",ans),ans=0;
		for(int i=0;i<=n+1;i++){
			g[i].clear();
			tps[i]=tpl[i]=tss[i]=tsl[i]=P[i]=0;
			for(int j=0;j<=n+1;j++)F[i][j]=G[i][j]=0;
		}
	}
}
