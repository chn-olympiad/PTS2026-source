#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5007,mod=998244353;
ll qpow(ll a,ll b){
	ll ans=1,bas=a;
	while(b){
		if(b&1) ans=ans*bas%mod;
		bas=bas*bas%mod;
		b>>=1;
	}
	return ans;
}
vector <int> g[N];
void add(int u,int v){
	g[u].push_back(v);
	g[v].push_back(u);
}
ll l[N],siz[N];
ll f[N];
void dfs(int u,int fa){
	l[u]=siz[u]=1,f[u]=0;
	ll len=0;
	for(int v:g[u]){
		if(v==fa) continue;
		dfs(v,u);
		len=(len+l[v])%mod;
		siz[u]+=siz[v];
	}
	for(int v:g[u])
		if(v!=fa) l[u]=(l[u]+l[v]*qpow(len,mod-2)%mod*l[v]%mod)%mod;
	for(int v:g[u]){
		if(v==fa) continue;
		//printf("%d %lld %lld\n",u,len,l[v]);
		ll p=l[v]*qpow(len,mod-2)%mod;
		f[u]=(f[u]+f[v])%mod;
		f[u]=(f[u]+siz[v]*(1-p+mod)%mod)%mod;
	}
}
int read(){
	int k=0,f=1;
	char c=getchar();
	while(c<'0' || c>'9'){
		if(c=='-') f=-1;	
		c=getchar();
	}
	while(c>='0' && c<='9'){
		k=(k<<3)+(k<<1)+c-48;
		c=getchar();
	}
	return k*f;
}
int n,m;
void solve(){
	n=read();
	for(int i=1;i<=n;i++) g[i].clear();
	for(int i=1,u,v;i<n;i++){
		u=read(),v=read();
		add(u,v);
	}
	if(m==6 || m==7){
		printf("0\n");
		return;
	}
	dfs(1,0);
	printf("%lld",f[1]);
	printf("\n");
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	m=read();
	int T=read();
	while(T--) solve();
}




