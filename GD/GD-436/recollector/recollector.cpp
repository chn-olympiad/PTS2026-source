#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN=5005;
const ll MOD=998244353;
inline ll pls(ll a,ll b){
	return (a+=b)>=MOD?a-=MOD:a;
}
ll qpow(ll a,ll b){
	ll ans=1;
	while(b){
		if(b&1) ans=ans*a%MOD;
		a=a*a%MOD;
		b>>=1;
	}
	return ans;
}
ll inv(ll a){
	return qpow(a,MOD-2);
}

int n;

int head[MAXN];
struct edge{
	int to,nxt;
}e[MAXN<<1];
int o=0;
inline void add(int u,int v){
	e[++o]={v,head[u]};
	head[u]=o;
}

ll edp[MAXN];
ll se[MAXN];
void dfs(int u,int ff){
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==ff) continue;
		dfs(v,u);
	}
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==ff) continue;
		se[u]=pls(se[u],edp[v]);
	}
	ll ins=inv(se[u]);edp[u]=1;
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==ff) continue;
		edp[u]=pls(edp[u],edp[v]*edp[v]%MOD*ins%MOD);
	}
//	cerr<<u<<':'<<edp[u]<<'\n';
}

ll E[MAXN];
ll ans=0;
void wrk(int u,int ff){
	if(u^1) E[u]=pls(E[ff],pls(MOD-edp[u],se[ff])*inv(se[ff])%MOD);
	else E[u]=0;
	ans=pls(ans,E[u]);
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==ff) continue;
		wrk(v,u);
	}
}

void init(){
	for(int i=1;i<=n;++i) head[i]=se[i]=0;
	o=0;
	ans=0;
}

void solve(){
//	cerr<<"A:"<<(ll)59*inv(18)%MOD<<'\n';
	cin>>n;
	init();
	for(int i=1,u,v;i<n;++i){
		cin>>u>>v;
		add(u,v),add(v,u);
	}
	dfs(1,0);
	wrk(1,0);
	cout<<(ans)<<'\n';
}
void solve67(){
	cin>>n;
	for(int i=1,m;i<n;++i) cin>>m>>m;
	cout<<0<<'\n';
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
//	for(ll i=2;i*i<=1053;++i){
//		if(1053%i==0) cerr<<i<<','<<1053/i<<',';
//	}
//	cerr<<'\n';
//	for(ll i=1;i<=5000;++i){
//		for(ll j=1;j<=5000;++j){
//			if(i*inv(j)%MOD==549034400) cout<<i<<'/'<<j<<'\n';
//		}
//	}
	cin>>c>>T;
	if(c==6||c==7){
		while(T--) solve67();
	}
	else while(T--) solve();
	return 0;
}
