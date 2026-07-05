#include<iostream>
#include<vector>
#define int long long
#define endl "\n"
using namespace std;
const int N=5005,mod=998244353;
int dep[N],n;
vector<int> edge[N];
void dfs(int u,int fa){
	dep[u]=1;
	for(int i=0;i<(int)edge[u].size();i++){
		int v=edge[u][i];
		if(v==fa)continue;
		dfs(v,u);
		dep[u]=max(dep[u],dep[v]+1);
	}
}
int f[N][N],g[N][N],h[N][N];
int res[N],s[N<<1],son[N],cntg[N],cnth[N];
int inv[N];
void dfs2(int u,int fa){
	for(int i=0;i<(int)edge[u].size();i++){
		int v=edge[u][i];
		if(v==fa)continue;
		dfs2(v,u);
	}
	int cnt=0;
	for(int i=0;i<(int)edge[u].size();i++){
		int v=edge[u][i];
		if(v==fa)continue;
		son[++cnt]=v;
	}
	if(!cnt){
		f[u][0]=0,f[u][1]=1;
		return;
	}
	g[0][0]=1;int tot=0;
	for(int i=1;i<=cnt;i++){
		int v=son[i];
		for(int j=0;j<=n;j++)g[i][j]=0;
		for(int j=0;j<=tot+dep[v];j++)s[j]=0;
		for(int j=0;j<=tot;j++){
			for(int k=0;k<=dep[v];k++)s[j+k]=(s[j+k]+g[i-1][j]*f[v][k])%mod;
		}
		tot+=dep[v];
		cntg[i]=tot;
		for(int j=0;j<=tot;j++)g[i][j]=s[j];
	}
	for(int i=0;i<=n;i++)h[cnt+1][i]=0;
	h[cnt+1][0]=1;tot=0;
	for(int i=cnt;i>=1;i--){
		int v=son[i];
		for(int j=0;j<=n;j++)h[i][j]=0;
		for(int j=0;j<=tot+dep[v];j++)s[j]=0;
		for(int j=0;j<=tot;j++){
			for(int k=0;k<=dep[v];k++)s[j+k]=(s[j+k]+h[i+1][j]*f[v][k])%mod;
		}
		tot+=dep[v];
		cnth[i]=tot;
		for(int j=0;j<=tot;j++)h[i][j]=s[j];
	}
	cnth[cnt+1]=0;
	for(int i=1;i<=cnt;i++){
		int v=son[i];
		for(int j=0;j<=cntg[i-1]+cnth[i+1];j++)s[j]=0;
		for(int j=0;j<=cntg[i-1];j++){
			for(int k=0;k<=cnth[i+1];k++)s[j+k]=(s[j+k]+g[i-1][j]*h[i+1][k])%mod;
		}
		int ans=0;
		for(int j=0;j<=dep[v];j++){
			for(int k=0;k<=cntg[i-1]+cnth[i+1];k++){
				int x=s[k]*f[v][j]%mod*j%mod*inv[j+k]%mod;
				f[u][j+1]=(f[u][j+1]+x)%mod;
				ans=(ans+x)%mod;
			}
		}
		res[v]=(mod+1-ans)%mod;
	}
//	cout<<u<<endl;
//	for(int i=0;i<=n;i++)cout<<f[u][i]<<" ";
//	cout<<endl;
}
void dfs3(int u,int fa){
	for(int i=0;i<(int)edge[u].size();i++){
		int v=edge[u][i];
		if(v==fa)continue;
		res[v]=(res[v]+res[u])%mod;
		dfs3(v,u);
	}
}
void solve(){
	cin>>n;
	inv[0]=inv[1]=1;
	for(int i=2;i<=n;i++)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	for(int i=1;i<=n;i++)edge[i].clear();
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	dfs(1,0),dfs2(1,0);
//	for(int i=1;i<=n;i++)cout<<res[i]<<" ";
//	cout<<endl;
	dfs3(1,0);
	int ans=0;
	for(int i=1;i<=n;i++)ans=(ans+res[i])%mod;
	cout<<ans<<endl;
	for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)f[i][j]=g[i][j]=h[i][j]=cntg[i]=cnth[i]=0;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	system("fc recollector7.ans recollector.out");
//	return 0;
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(false);
	int c,T;
	cin>>c>>T;
	while(T--)solve();
}
