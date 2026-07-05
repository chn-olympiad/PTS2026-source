#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N=5005,mod=998244353;

struct node{int v,p;};

int n,now;
int f[N],d[N],sz[N],dep[N],p[N][N],c[N][N];

vector<int>e[N];

int qpow(int a,int p=mod-2){
	int res=1;
	for(;p;p>>=1,a=a*a%mod)if(p&1)res=res*a%mod;
	return res;
}
void calc(int u,int now,int fa){
	if(e[u][now]==fa)++now;
	int son=e[u][now];
	if(now==e[u].size()){
		int res=0,P=1,sum=0;
		for(auto v:e[u]){
			if(v==fa)continue;
			P=(P*p[v][d[v]])%mod;
			sum=(sum+d[v])%mod;
		}
		for(auto v:e[u]){
			if(v==fa)continue;
			c[u][v]=(c[u][v]+d[v]*qpow(sum)*P%mod%mod)%mod;
			p[u][d[v]+1]=(p[u][d[v]+1]+d[v]*qpow(sum)%mod*P%mod)%mod;
		}
		return;
	}
	for(int i=1;i<=dep[son];i++){
		if(p[son][i]){
			d[son]=i;
			calc(u,now+1,fa);
		}
	}
}
void dfs(int u,int fa){
	sz[u]=1;dep[u]=1;
	if(e[u].size()==1){
		f[u]=0;p[u][1]=1;
		return;
	}
	for(auto v:e[u]){
		if(v==fa)continue;
		dfs(v,u);dep[u]=max(dep[u],dep[v]+1);
		sz[u]+=sz[v];f[u]=(f[u]+f[v])%mod;
	}
	now=0;
	calc(u,0,fa);
	for(auto v:e[u]){
		if(v==fa)continue;
		f[u]=(f[u]+c[u][v]*(sz[u]-sz[v]-1)%mod)%mod;
	}
}
void solve(){
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	cout<<f[1]<<'\n';
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++)p[i][j]=c[i][j]=0;
		e[i].clear();f[i]=0;
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)solve();
	return 0;
}
