#include <bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=5e3+10,P=998244353;
const long long INF=0x3f3f3f3f,INFLL=0x3f3f3f3f3f3f3f3fll;
int C,T,n,ans,fa[MAXN],sz[MAXN],p[MAXN],inv[MAXN];
int dp[MAXN][MAXN];
int qpow(int a,int b){
	int res=1,base=a%P;
	while(b){
		if(b&1) res*=base,res%=P;
		base*=base,base%=P;
		b>>=1;
	}
	return res;
}
vector<int> G[MAXN],vec,has[MAXN];
void dfs0(int u,int i,int q){
	if(i==G[u].size()){
		int sum=0;
		for(int x:vec) sum+=x;
		for(int ii=0,j=0;ii<vec.size();ii++,j++){
			dp[u][vec[ii]+1]=(dp[u][vec[ii]+1]+q*vec[ii]%P*inv[sum])%P;
			if(G[u][j]==fa[u]) j++;
			p[G[u][j]]=(p[G[u][j]]+q*vec[ii]%P*inv[sum])%P;
		}
	}
	else if(G[u][i]==fa[u]) dfs0(u,i+1,q);
	else{
		int v=G[u][i];
		for(int x,j=0;j<has[v].size();j++){
			x=has[v][j];
			vec.push_back(x);
			dfs0(u,i+1,q*dp[v][x]%P);
			vec.pop_back();
		}	
	}
}
void dfs(int u){
	sz[u]=1;
	for(int v:G[u]){
		if(v==fa[u]) continue;
		fa[v]=u,dfs(v);
		sz[u]+=sz[v];
	}
	vec.clear();
	if(sz[u]==1) dp[u][1]=1;
	else dfs0(u,0,1);
	for(int i=1;i<=n;i++) if(dp[u][i]) has[u].push_back(i);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	for(int i=1;i<=MAXN-5;i++){
		inv[i]=qpow(i,P-2);
	}
	cin>>C>>T;
	while(T--){
		cin>>n,ans=0;
		memset(p,0,sizeof(p)),memset(dp,0,sizeof(dp));
		for(int i=1;i<=n;i++) G[i].clear(),has[i].clear();
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		fa[1]=0,dfs(1);
		for(int i=2;i<=n;i++){
			ans=(ans+(1-p[i]+P)*sz[i])%P; 
		}
		cout<<ans<<"\n";
	}
	return 0;
}
