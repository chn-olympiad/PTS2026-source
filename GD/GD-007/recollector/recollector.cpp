#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int MAXN=5005,MOD=998244353;
int n,l[MAXN],dep[MAXN],siz[MAXN],hson[MAXN];vector<int> edg[MAXN]; 
ll dp[MAXN][MAXN],ans[MAXN],f[MAXN],tf[MAXN],inv[MAXN];
ll ksm(ll a,int b=MOD-2){ll r=1;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD,b>>=1;}return r;}
// dp[i][j] the prob of vertex i, length of heavy chain = j
void dfs(int u,int fa){
	l[u]=siz[u]=1;hson[u]=0;
	for(int v:edg[u]) if(v!=fa){
		dep[v]=dep[u]+1;
		dfs(v,u);
		l[u]=max(l[u],l[v]+1);
		if(l[v]>l[hson[u]]) hson[u]=v;
	}
//	cerr<<u<<" -> "<<hson[u]<<endl;
	if(!hson[u]){dp[u][1]=1;return;}
	memset(f,0,sizeof(f));
	f[0]=1;
	for(int v:edg[u]) if(v!=fa&&v!=hson[u]){
		// f -> f * dp[v]
		memset(tf,0,sizeof(tf));
		for(int i=0;i<=siz[u];i++) if(f[i]) for(int j=0;j<=l[v];j++) if(dp[v][j])
			(tf[i+j]+=f[i]*dp[v][j])%=MOD;
		memcpy(f,tf,sizeof(tf));
		siz[u]+=l[v];
	}
	// calculate hson
	for(int i=0;i<=siz[u];i++) if(f[i]) for(int j=0;j<=l[hson[u]];j++) if(dp[hson[u]][j]){
//		cerr<<"get "<<i<<' '<<j<<' '<<f[i]<<' '<<dp[hson[u]][j]<<'\n';
		ll haha=f[i]*dp[hson[u]][j]%MOD*inv[i+j]%MOD*j%MOD;
		(ans[hson[u]]+=haha)%=MOD;
		(dp[u][j+1]+=haha)%=MOD;
	}
	// add hson
	{
		int v=hson[u];
		memset(tf,0,sizeof(tf));
		for(int i=0;i<=siz[u];i++) if(f[i]) for(int j=0;j<=l[v];j++) if(dp[v][j])
			(tf[i+j]+=f[i]*dp[v][j])%=MOD;
		memcpy(f,tf,sizeof(tf));
		siz[u]+=l[v];
	}
	for(int v:edg[u]) if(v!=fa&&v!=hson[u]){
		// tf -> f/dp[v]
		memset(tf,0,sizeof(tf));
		ll co=ksm(dp[v][l[v]]);
		for(int i=siz[u];i>=l[v];i--){
			ll cur=f[i];
			for(int j=1;j<l[v];j++) (cur-=tf[i-j]*dp[v][j])%=MOD;
			tf[i-l[v]]=(cur+MOD)%MOD*co%MOD;
		}
		// calculate v
		for(int i=0;i<=siz[u];i++) if(tf[i]) for(int j=0;j<=l[v];j++) if(dp[v][j]){
			ll haha=tf[i]*dp[v][j]%MOD*inv[i+j]%MOD*j%MOD;
			(ans[v]+=haha)%=MOD;
			(dp[u][j+1]+=haha)%=MOD;
		}
	}
}
void dfs1(int u,int fa){
	for(int v:edg[u]) if(v!=fa){
		ans[v]+=ans[u];
		dfs1(v,u);
	} 
}
void solve(){
	cin>>n;
	for(int i=0;i<=n+1;i++) edg[i].clear();
	memset(dp,0,sizeof(dp));
	memset(ans,0,sizeof(ans));
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		edg[u].push_back(v);
		edg[v].push_back(u);
	}
	dfs(1,0);dfs1(1,0);
	ll sum=0;
	for(int i=1;i<=n;i++){
		ll cur=dep[i]-ans[i];
//		cerr<<(cur%MOD+MOD)%MOD<<" \n"[i==n];
		(sum+=cur)%=MOD;
	}
	cout<<(sum%MOD+MOD)%MOD<<'\n';
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	for(int i=1;i<MAXN;i++) inv[i]=ksm(i,MOD-2);
	int c,T;cin>>c>>T;
	while(T--) solve();
}

