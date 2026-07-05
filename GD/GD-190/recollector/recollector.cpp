#include <bits/stdc++.h>
using namespace std;
const int N=5e3+5,mod=998244353;
int type,t,n,dp[N][N],siz[N],a[N][N],b[N][N],p[N],ans=0;
int hx[N],hy[N],sx[N],sy[N],tx[N],ty[N],inv[N];
vector<int>g[N];
void init(){
	ans=0;
	for(int i=1;i<=n;i++){
		g[i].clear(),siz[i]=0;
		for(int j=0;j<=n;j++)dp[i][j]=0;
	}
}
int ksm(int a,int b){
	int sum=1;
	while(b){
		if(b&1)sum=1ll*sum*a%mod;
		a=1ll*a*a%mod,b>>=1;
	}
	return sum;
}
void add(int &x,int y){
	x+=y;
	if(x>=mod)x-=mod;
}
void dfs(int u,int fa){
	siz[u]=1;
	for(int i=0;i<(int)g[u].size();i++){
		int v=g[u][i];
		if(v==fa){
			g[u].erase(g[u].begin()+i);
			break;
		}
	}
	if(g[u].empty()){
		dp[u][1]=hx[u]=hy[u]=1;
		return;
	}
	hx[u]=n,hy[u]=0;
	for(int i=0;i<(int)g[u].size();i++){
		int v=g[u][i];
		dfs(v,u);
		siz[u]+=siz[v],hx[u]=min(hx[u],hx[v]+1),hy[u]=max(hy[u],hy[v]+1);
	}
	a[0][0]=b[g[u].size()+1][0]=1;
	for(int i=1,x=0,y=0;i<=(int)g[u].size();i++){
		int v=g[u][i-1];
		for(int j=x;j<=y;j++)for(int k=hx[v];k<=hy[v];k++){
			add(a[i][j+k],1ll*a[i-1][j]*dp[v][k]%mod);
		}
		x+=hx[v],y+=hy[v],sx[i]=x,sy[i]=y;
	}
	for(int i=(int)g[u].size(),x=0,y=0;i>=1;i--){
		int v=g[u][i-1];
		for(int j=x;j<=y;j++)for(int k=hx[v];k<=hy[v];k++){
			add(b[i][j+k],1ll*b[i+1][j]*dp[v][k]%mod);
		}
		x+=hx[v],y+=hy[v],tx[i]=x,ty[i]=y;
	}
	for(int i=1;i<=(int)g[u].size();i++){
		int v=g[u][i-1];
		for(int j=0;j<=siz[u];j++)p[j]=0;
		for(int j=sx[i-1];j<=sy[i-1];j++)for(int k=tx[i+1];k<=ty[i+1];k++){
			add(p[j+k],1ll*a[i-1][j]*b[i+1][k]%mod);
		}
		for(int j=hx[v];j<=hy[v];j++)for(int k=tx[1]-hx[v];k<=ty[1]-hy[v];k++){
			int e=1ll*j*inv[j+k]%mod*dp[v][j]%mod*p[k]%mod;
			add(dp[u][j+1],e);
			add(ans,1ll*e*(siz[u]-siz[v]-1)%mod);
		}
	}
	for(int i=0;i<=(int)g[u].size()+1;i++){
		sx[i]=sy[i]=tx[i]=ty[i]=0;
		for(int j=0;j<=siz[u];j++)a[i][j]=b[i][j]=0;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >>type>>t;
	while(t--){
		cin >>n;
		init(); 
		for(int i=1,x,y;i<n;i++){
			cin >>x>>y;
			g[x].push_back(y),g[y].push_back(x);
		}
		for(int i=0;i<=n;i++)inv[i]=ksm(i,mod-2);
		dfs(1,0);
		cout <<ans<<"\n";
	}
	return 0;
} 
