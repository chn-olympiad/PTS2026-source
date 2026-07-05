#include <bits/stdc++.h>
#define ll long long
#define pb push_back
using namespace std;
const int N=5005;
const ll MOD=998244353;
vector<vector<int>> G(N);
ll f[N],g[N][N],h[N][N],h1[N],inv[N];
int sz[N];
ll qpow(ll x,ll y)
{
	ll ans=1;
	while(y)
	{
		if(y&1) ans=ans*x%MOD;
		x=x*x%MOD;
		y>>=1;
	}
	return ans;
}
void dfs(int u,int fa)
{
	sz[u]=1,h[u][0]=1,g[u][0]=1;
	vector<int> V;
	for(auto v:G[u]){
		if(v==fa) continue;
		dfs(v,u);
//		int cnt1=1,cnt2=0,cnt3=1;
vector<pair<int,int>> opt;int cnt=0;
		for(int i=1;i<=sz[v];i++){
			int sum=0;
			for(int j=0;j<=sz[u];j++) {
				(sum+=i*inv[i+j]%MOD*h[u][j]%MOD)%=MOD;
//				cout<<"what: "<<i<<" "<<j<<" "<<(h[u][j]+MOD)%MOD<<'\n';
			}
			(cnt+=sum*g[v][i]%MOD)%=MOD;
//			for(int j=0;j<=sz[u];j++) h1[j]=(1-sum*g[v][i]%MOD)*h1[j]%MOD;
//			(g[u][i]+=sum*g[v][i]%MOD)%=MOD;
//cout<<i<<" "<<u<<" "<<v<<" "<<sum<<endl; 
			opt.pb({i,sum*g[v][i]%MOD});
			f[v]=(f[v]+sum*g[v][i]%MOD)%MOD;
			for(auto it:V) f[it]=f[it]*(1-sum*g[v][i]%MOD)%MOD;
		}
		for(int j=0;j<=sz[u];j++) g[u][j]=(1-cnt)*g[u][j]%MOD;
		for(auto it:opt) (g[u][it.first]+=it.second)%=MOD;
//		cout<<"dsadsad"<<opt[1].first<<" "<<opt[1].second<<" "<<(1-cnt+MOD)%MOD<<endl;
//		for(int i=1;i<=5;i++) cout<<(g[u][i]+MOD)%MOD<<" ";cout<<'\n';
		for(int i=0;i<=sz[u]+sz[v];i++) h1[i]=0;
		for(int i=0;i<=sz[u];i++){
			for(int j=1;j<=sz[v];j++){
				(h1[i+j]+=h[u][i]*g[v][j]%MOD)%=MOD;
			}
		}
		for(int i=0;i<=sz[u]+sz[v];i++) h[u][i]=h1[i];
		sz[u]+=sz[v];V.pb(v); 
	}
	for(int i=sz[u];i>=1;i--) g[u][i]=g[u][i-1];
//	cout<<u<<endl;
//	for(int i=1;i<=sz[u];i++) cout<<(g[u][i]+MOD)%MOD<<"?";cout<<'\n';
}
int ans=0;
void dfs2(int u,int fa,int x)
{
	ans=(ans+x)%MOD;
//	cout<<u<<" "<<x<<endl;
	for(auto v:G[u]){
		if(v==fa) continue;
		dfs2(v,u,(x+(1-f[v]))%MOD);
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(nullptr);
	ios::sync_with_stdio(false);

	int c,T;cin>>c>>T;
	for(int i=1;i<=5000;i++) inv[i]=qpow(i,MOD-2); 
//	cout<<3*inv[10]%MOD<<" "<<inv[2]<<" "<<inv[5]<<endl;
//	cout<<(11*inv[5]%MOD+13*inv[4]%MOD+1)%MOD<<endl;
	while(T--)
	{
		int n;cin>>n;ans=0;
		for(int i=1;i<=n;i++) G[i].clear();
		for(int i=1;i<=n;i++) for(int j=0;j<=n;j++) g[i][j]=h[i][j]=0;
		for(int i=1;i<=n;i++) f[i]=0;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			G[u].pb(v);
			G[v].pb(u);
		}
		dfs(1,0);dfs2(1,0,0);
//		for(int i=1;i<=n;i++) cout<<(f[i]+MOD)%MOD<<" ";cout<<'\n';
		cout<<(ans+MOD)%MOD<<'\n';
	}
}
/*
绷不住了 
有点破防
一直在调，调了5h，想跳了 

*/ 
