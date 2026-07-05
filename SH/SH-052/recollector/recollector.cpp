#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5e3+10,M=998244353;
int inv[N];
int qpow(int a,int b){
	if(b==0) return 1;
	int c=qpow(a,b/2);
	if(b&1) return c*c%M*a%M;
	return c*c%M;
}

int n;
vector<int> g[N];
int sz[N],mx[N],f[N],cnt[N];
int dp[N][N],l[N][N],r[N][N],lmx[N],rmx[N],t[N],ans=0;
int son[N][N],k[N];
inline void pre(){
	cnt[0]=-1;
	for(int i=1;i<=5e3;i++) inv[i]=qpow(i,M-2);
	return;
}
void dfs(int u,int fa){
	f[u]=fa;sz[u]=1;cnt[u]=cnt[fa]+1;ans=(ans+cnt[u])%M;
	for(int v:g[u]){
		if(v==fa) continue;
		dfs(v,u);
		sz[u]+=sz[v];mx[u]=max(mx[u],mx[v]);son[u][++k[u]]=v;
	}
	mx[u]++;
	if(k[u]==0){
		dp[u][1]=1;
		return;
	}
	lmx[0]=0;l[0][0]=1;
	for(int i=1;i<=k[u];i++){
		int v=son[u][i];
		lmx[i]=lmx[i-1]+mx[v];
		for(int j=0;j<=lmx[i];j++) l[i][j]=0;
		for(int p=0;p<=lmx[i-1];p++){
			for(int q=0;q<=mx[v];q++){
				l[i][p+q]=(l[i][p+q]+l[i-1][p]*dp[v][q]%M)%M;
			}
		}
		
	}
	rmx[k[u]+1]=0;r[k[u]+1][0]=1;
	for(int i=k[u];i>=1;i--){
		int v=son[u][i];
		rmx[i]=rmx[i+1]+mx[v];
		for(int j=0;j<=rmx[i];j++) r[i][j]=0;
		for(int p=0;p<=rmx[i+1];p++){
			for(int q=0;q<=mx[v];q++){
				r[i][p+q]=(r[i][p+q]+r[i+1][p]*dp[v][q]%M)%M;
			}
		}
	
	}
	for(int i=1;i<=k[u];i++){
		int v=son[u][i];
		int mxt=lmx[i-1]+rmx[i+1];
		for(int j=0;j<=mxt;j++) t[j]=0;
		for(int p=0;p<=lmx[i-1];p++)
			for(int q=0;q<=rmx[i+1];q++) t[p+q]=(t[p+q]+l[i-1][p]*r[i+1][q]%M)%M;
		/*
		if(u==1){
			cout<<"i = "<<i<<'\n';
			for(int j=0;j<=lmx[i];j++) cout<<l[i][j]<<' ';
			cout<<'\n';
			for(int j=0;j<=rmx[i];j++) cout<<r[i][j]<<' ';
			cout<<'\n';
			for(int j=0;j<=mxt;j++) cout<<t[j]<<' ';
			cout<<'\n';
		}	
		*/
		for(int p=0;p<=mx[v];p++)
			for(int q=0;q<=mxt;q++){
				int s=dp[v][p]*t[q]%M*p%M*inv[p+q]%M;
				dp[u][p+1]=(dp[u][p+1]+s)%M;
				ans=(ans+M-s*sz[v]%M)%M;
			}
	}
	return;
}
void MAIN(){
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		g[u].push_back(v);g[v].push_back(u);
	}
	dfs(1,0);
	cout<<ans<<'\n';
	/*
	for(int i=1;i<=n;i++){
		for(int j=0;j<=mx[i];j++){
				cout<<dp[i][j]<<" ";
		}
		cout<<'\n';
	}
	*/
	ans=0;
	for(int i=1;i<=n;i++){
		g[i].clear();mx[i]=0;k[i]=0;
		for(int j=0;j<=n;j++) dp[i][j]=0;
	}
	return;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	pre();
	int c,t;cin>>c>>t;
	while(t--) MAIN();
	return 0;
}
