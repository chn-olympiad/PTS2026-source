#include<bits/stdc++.h>
using namespace std;
const int N=5005,mod=998244353;
int _,t,n,inv[N];
vector<int>g[N];
int pre[N],pre2[N],p[N][N],suf[N][N],dp[N],msum[N],dep[N],c[N],cnt[N],id[N],ret;
int fmi(int k,int t){
	int ans=1;
	for(;t;k=1ll*k*k%mod,t>>=1)if(t&1)ans=1ll*ans*k%mod;
	return ans;
}
void dfs(int u,int fa){
	if(g[u].size()==(fa!=0))return p[u][1]=1,dep[u]=1,void();
	int cc=0,md=0;
	for(int v:g[u])if(v!=fa)id[v]=++cc,dfs(v,u),md=max(md,dep[v]);
	dep[u]=md+1;
	suf[cc+1][0]=1;
	for(int i=1;i<=cc+1;i++)msum[i]=0;
	for(int i=g[u].size()-1;i>=0;i--){
		int v=g[u][i];
		if(v==fa)continue;
		for(int j=1;j<=dep[v];j++)if(p[v][j])for(int k=0;k<=msum[id[v]+1];k++){
			(suf[id[v]][j+k]+=1ll*p[v][j]*suf[id[v]+1][k]%mod)%=mod;
		}
		for(int j=msum[id[v]+1]+dep[v];j;j--){
			if(suf[id[v]][j]){msum[id[v]]=j;break;}
		}
	}
	int ms=0;memset(pre,0,sizeof(pre)),pre[0]=1;
	for(int v:g[u]){
		if(v==fa)continue;
		for(int j=0;j<=ms;j++)if(pre[j])for(int k=0;k<=msum[id[v]+1];k++){
			(dp[j+k]+=1ll*pre[j]*suf[id[v]+1][k]%mod)%=mod;
		}
		int pl=0;
		for(int j=ms+msum[id[v]+1];j;j--){
			if(dp[j]){pl=j;break;}
		}
//		cerr<<u<<' '<<v<<' '<<pl<<'\n';
//		for(int j=0;j<=pl;j++)cerr<<dp[j]<<' ';cerr<<'\n'; 
		for(int j=1;j<=dep[v];j++)if(p[v][j])for(int k=0;k<=pl;k++){
			int x=1ll*p[v][j]*dp[k]%mod*j%mod*inv[j+k]%mod;
			(c[v]+=x)%=mod,(p[u][j+1]+=x)%=mod;
		}
		for(int i=0;i<=pl;i++)dp[i]=0;
//		cerr<<v<<' '<<c[v]<<'\n';
		for(int j=1;j<=dep[v];j++)if(p[v][j])for(int k=0;k<=ms;k++){
			(pre2[j+k]+=1ll*p[v][j]*pre[k]%mod)%=mod;
		}
		for(int j=ms+dep[v];j;j--){
			if(pre2[j]){ms=j;break;}
		}
		for(int j=0;j<=ms;j++)pre[j]=pre2[j],pre2[j]=0;
//		cerr<<'@'<<v<<' '<<ms<<'\n';
	}
	for(int i=1;i<=cc+1;i++)for(int j=0;j<=msum[i];j++)suf[i][j]=0;
}
void dfs2(int u,int fa){
	if(u!=1)cnt[u]=(cnt[fa]+(1+mod-c[u]))%mod,(ret+=cnt[u])%=mod;
	for(int v:g[u])if(v!=fa)dfs2(v,u);
}
void solve(){
	cin>>n;
	if(n==1)return cout<<0<<'\n',void();
	for(int i=1;i<=n;i++)g[i].clear(),c[i]=0;
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)p[i][j]=0;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		g[u].push_back(v),g[v].push_back(u);
	}
	ret=0,dfs(1,0),dfs2(1,0),cout<<ret<<'\n';
}
void init(){for(int i=1;i<N;i++)inv[i]=fmi(i,mod-2);}
int main(){
//	system("fc recollector7.ans recollector.out");return 0;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	init();
	cin>>_>>t;while(t--)solve();
} 
