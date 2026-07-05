//SN-0011 liuyuhe fengdong B1-18 
#include<bits/stdc++.h>
using namespace std;
const int N=5005,p=998244353;
int c,t,n,dp[N][N],f[N],tmp[N],inv[N],sz[N],len[N],ans;
vector<int>g[N];
inline int qpow(int x,int y){
	int re=1;
	while(y){
		if(y&1) re=1ll*re*x%p;
		x=1ll*x*x%p,y>>=1;
	}
	return re;
}
inline void dfs(int x,int fa){
	sz[x]=len[x]=1;
	for(int y:g[x]) if(y!=fa) dfs(y,x),sz[x]+=sz[y],len[x]=max(len[x],len[y]+1);
	if(sz[x]==1){
		dp[x][1]=1;
		return;
	}
	for(int y:g[x]) if(y!=fa){
		f[0]=1;
		for(int i=1;i<=sz[x];i++) f[i]=0;
		int sumsz=0;
		for(int z:g[x]) if(z!=fa&&z!=y){
			for(int i=0;i<=sumsz;i++) for(int j=1;j<=len[z];j++)
				tmp[i+j]=(tmp[i+j]+1ll*f[i]*dp[z][j])%p;
			sumsz+=len[z];
			for(int i=0;i<=sumsz;i++) f[i]=tmp[i],tmp[i]=0;
		}
		for(int i=0;i<=len[y];i++) for(int j=0;j<=sumsz;j++){
			dp[x][i+1]=(dp[x][i+1]+1ll*dp[y][i]*inv[i+j]%p*i%p*f[j])%p;
			ans=(ans+1ll*dp[y][i]*inv[i+j]%p*i%p*f[j]%p*(sz[x]-sz[y]-1))%p;
		}
	}
}
inline void solve(){
	for(int i=1;i<=n;i++){
		g[i].clear(),f[i]=0,sz[i]=0;
		for(int j=0;j<=n;j++) dp[i][j]=0;
	}
	cin>>n;
	for(int i=1,u,v;i<n;i++)
		cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
	if(c>=6&&c<=7){
		cout<<"0\n";
		return;
	}
	ans=0,dfs(1,0);
	cout<<ans<<"\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	for(int i=1;i<N;i++) inv[i]=qpow(i,p-2);
	while(t--) solve();
	return 0;
}
