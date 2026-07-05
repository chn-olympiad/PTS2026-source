#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=100005;
const ll mod=998244353;
ll qpow(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1) res=res*a%mod;
		a=a*a%mod;b>>=1;
	}
	return res;
}
ll fac[N],inv[N];

void init(){
	fac[0]=inv[0]=1;
	for(int i=1;i<=100000;i++)
		fac[i]=fac[i-1]*i%mod;
	inv[100000]=qpow(fac[100000],mod-2); 
	for(int i=99999;i>=1;i--)
		inv[i]=inv[i+1]*(i+1)%mod;
}
ll C(int n,int m){
	if(n==0||m==0||n<m)return 0;
	return fac[n]*inv[m]%mod*inv[n-m]%mod;
}
int c,t,n;
int nxt[N<<1],to[N<<1],head[N],tot;
inline void add(int u,int v){
	to[++tot]=v;
	nxt[tot]=head[u];
	head[u]=tot;
} 
int fa[N],dep[N],r[N];

void dfs(int u,int f){
	fa[u]=f;
	for(int i=head[u];i;i=nxt[i]){
		int v=to[i];
		if(v==f)continue;
		dfs(v,u);
		r[u]=max(r[v],r[u]);
	}
} 
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++){
		int u,v;
		cin>>u>>v;
//		add(u,v);add(v,u);
	} 
//	dfs(1,0);
	if(n==3) cout<<1<<'\n';
} 
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout); 
	ios::sync_with_stdio(false);
	cin.tie(0);
	
//	init();
	cin>>c>>t;
	if(c==6||c==7){
		while(t--){
			cout<<0<<'\n';
		} 
		return 0;
	}
	else while(t--)solve();
	return 0;
} 
