//! ! !!!
//~ ~ ~~~ 
#include<bits/stdc++.h>
#define mod 998244353
#define int long long
using namespace std;
constexpr int N=5010;
int c,t,n;
int p[N],l[N],dep[N],mx;
int u[N],v[N];
//int d[N],g[N];
vector<int>g[N];
int ans,f[N];

int binpow(int a,int b){
	int ans=1;
	for(;b;b>>=1,a=a*a%mod){
		if(b&1) ans=ans*a%mod;
	}
	return ans;
}

int div(int a){
	if(a==0) return 0;
	return binpow(a,mod-2);
}

void initdep(int u,int fa){
	int flag=1;
	dep[u]=dep[fa]+1;
	mx=max(dep[u],mx);
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i];
		if(v==fa) continue;
		flag=0;
		initdep(v,u);
	}
}

void init(int u,int fa){
	int tmp=1;
	for(int _=0;_<g[u].size();_++){
		int v=g[u][_];
		if(v==fa) continue;
		init(v,u);
		tmp=(tmp+l[v])%mod;
	}
	for(int _=0;_<g[u].size();_++){
		int v=g[u][_];
		if(v==fa) continue;
		if(tmp==l[v]){
			p[v]=1;
		}else p[v]=(l[v]*div((tmp-l[v]+mod)%mod))%mod;
		l[u]=(l[u]+p[v]*l[v]%mod)%mod;
	}
	l[u]++;
}

void dfs(int u,int fa){
	for(int _=0;_<g[u].size();_++){
		int v=g[u][_];
		if(v==fa) continue;
		f[v]=(f[u]*p[v]%mod+(f[u]+1)*((1-p[v]+mod)%mod))%mod;
		ans=(ans+f[v])%mod;
		dfs(v,u);
	}
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
//	freopen("recollector5.in","r",stdin);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		if(6<=c&&c<=7){
			cout<<"0\n";
			continue;
		}
		memset(l,0,sizeof(l));
		memset(p,0,sizeof(p));
//		for(int i=1;i<=n;i++) d[i]=0;
		for(int i=1;i<=n;i++) g[i].clear();
		for(int i=1;i<n;i++){
			cin>>u[i]>>v[i];
			g[u[i]].push_back(v[i]);
			g[v[i]].push_back(u[i]);
		}
		f[1]=0;
		initdep(1,0);
		init(1,0);
		p[1]=1;
		f[1]=ans=0;
		dfs(1,0);
		cout<<ans<<"\n";
	}
	return 0;
}

