#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int maxn=5e3+10;
const int mod=998244353;
inline ll qpow(ll x,ll y){
	ll r=1;
	while(y){
		if(y&1) r=r*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return r;
}
int n,f[maxn][maxn],g[maxn][maxn],sz[maxn],tmp[maxn],d[maxn],l[maxn][maxn];
ll inv[maxn<<1],p[maxn];
vector<int> e[maxn];
void dfs(int x,int fa){
	sz[x]=d[x]=1;
	int tot=0;
	f[0][0]=1;
	for(int i=1;i<=e[x].size();i++){
		int y=e[x][i-1];
		if(y==fa){
			continue;
		}
		dfs(y,x);
		sz[x]+=sz[y];
		d[x]=max(d[x],d[y]+1);
		tot+=d[y];
	}
	for(int i=1;i<=e[x].size();i++){
		int y=e[x][i-1];
		if(y==fa){
			for(int j=0;j<=n;j++) f[i][j]=f[i-1][j];
			continue;
		}
		tot+=d[y];
		for(int j=0;j<=n;j++) f[i][j]=0;
		for(int j=0;j<=tot;j++)
			for(int k=0;k<=min(d[y],j);k++)
				(f[i][j]+=(ll)f[i-1][j-k]*l[y][k]%mod)%=mod;
	}
	tot=0;
	for(int i=0;i<=n;i++) g[e[x].size()+1][i]=0;
	g[e[x].size()+1][0]=1;
	for(int i=e[x].size();i;i--){
		int y=e[x][i-1];
		if(y==fa){
			for(int j=0;j<=n;j++) g[i][j]=g[i+1][j];
			continue;
		}
		tot+=d[y];
		for(int j=0;j<=n;j++) g[i][j]=0;
		for(int j=0;j<=tot;j++)
			for(int k=1;k<=min(d[y],j);k++)
				(g[i][j]+=(ll)g[i+1][j-k]*l[y][k]%mod)%=mod;
	}
	for(int i=1;i<=e[x].size();i++){
		int y=e[x][i-1];
		if(y==fa) continue;
		for(int j=0;j<=n;j++) tmp[j]=0;
		for(int j=0;j<=tot;j++)
			for(int k=0;k<=tot-j;k++)
				(tmp[j+k]+=(ll)f[i-1][j]*g[i+1][k]%mod)%=mod;
		for(int j=1;j<=d[y];j++)
			for(int k=0;k<=tot;k++)
				(p[y]+=(ll)l[y][j]*tmp[k]%mod*j%mod*inv[j+k]%mod)%=mod;
		for(int j=1;j<=d[x];j++)
			for(int k=j-1;k<=tot;k++)
				(l[x][j]+=(ll)tmp[k-j+1]*l[y][j-1]%mod*(j-1)%mod*inv[k]%mod)%=mod;
	}
	if(x^1&&e[x].size()==1) l[x][1]=1;
}
inline void sol(){
	memset(p,0,sizeof(p));
	memset(l,0,sizeof(l));
	cin>>n;
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	dfs(1,0);
	ll ans=0;
	for(int i=2;i<=n;i++)
		(ans+=(ll)(1-p[i])*sz[i])%=mod;
	cout<<(ans+mod)%mod<<endl;
	
	
}
inline void init(){
	for(int i=1;i<=1e4;i++)
		inv[i]=qpow(i,mod-2);
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	int c,t;cin>>c>>t;
	while(t--) sol();
	return 0;
}
