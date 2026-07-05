#include<bits/stdc++.h>
#define fir first
#define se second
using namespace std;
typedef long long ll;
typedef pair<int,int> PII;
template <typename ty>
inline void read(ty &x) {
	x=0; bool f=0; char c=getchar();
	while(c<'0'||c>'9') {
		if(c=='-') f=1;
		c=getchar();
	}
	while(c>='0'&&c<='9') {
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	if(f) x=-x;
}
template <typename ty,typename ...T>
inline void read(ty &x,T &...te) {
	read(x); read(te...);
}
const int N=5005,M=1e4+5;
const int MOD=998244353;
int head[N],nxt[M],to[M],num;
void add(int u,int v) {
	++num; nxt[num]=head[u]; to[num]=v; head[u]=num;
}
ll f[N][N];
ll g[N],h[N],oth[N];
int dep[N]; 
ll inv[N];
ll res;
int n;
ll qpow(ll a,int b) {
	ll ans=1;
	while(b) {
		if(b&1) ans=ans*a%MOD;
		a=a*a%MOD;
		b>>=1;
	}
	return ans;
}
int sz[N];
void dfs(int u,int fa) {
	dep[u]=1; sz[u]=1;
	for(int i=head[u];i;i=nxt[i]) {
		int v=to[i];
		if(v==fa) continue;
		dfs(v,u);
		dep[u]=max(dep[u],dep[v]+1);
		sz[u]+=sz[v];
		(res+=sz[v])%=MOD;
	}
	if(dep[u]==1) {
		f[u][1]=1;
		return ;
	}
	for(int j=0;j<=n;j++) g[j]=0;
	g[0]=1; int tot=0;
	for(int i=head[u];i;i=nxt[i]) {
		int v=to[i];
		if(v==fa) continue;
		for(int k1=tot;k1>=0;k1--) {
			for(int k2=1;k2<=dep[v];k2++) 
				(g[k1+k2]+=g[k1]*f[v][k2])%=MOD;
			g[k1]=0;
		}
		tot+=dep[v];
	}
	for(int i=head[u];i;i=nxt[i]) {
		int v=to[i];
		if(v==fa) continue;
		for(int j=0;j<=tot;j++) h[j]=g[j];
		ll iv=qpow(f[v][dep[v]],MOD-2);
		for(int j=tot-dep[v];j>=0;j--) {
			ll t=h[j+dep[v]]*iv%MOD;
			for(int k=1;k<=dep[v];k++) (h[j+k]-=t*f[v][k])%=MOD;
			oth[j]=t;
			for(int k=1;k<=dep[v];k++) {
				ll t=oth[j]*f[v][k]%MOD*k%MOD*inv[j+k]%MOD;
				(f[u][k+1]+=t)%=MOD;
				(res-=t*sz[v])%=MOD;
			}
		}
	}
}
void solve() {
	read(n);
	for(int i=1;i<=n;i++) head[i]=0; num=0;
	for(int i=1;i<=n;i++)
		for(int j=0;j<=n;j++) 
			f[i][j]=0;
	for(int j=0;j<=n;j++) g[j]=h[j]=oth[j]=0;
	
	for(int i=1;i<=n;i++) inv[i]=qpow(i,MOD-2);
	for(int i=1;i<n;i++) {
		int u,v;
		read(u,v);
		add(u,v);
		add(v,u);
	}
	res=0;
	dfs(1,-1); 
	res=(res+MOD)%MOD;
	printf("%lld\n",res);
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	read(c,T);
	while(T--) 
		solve();
	return 0;
}
