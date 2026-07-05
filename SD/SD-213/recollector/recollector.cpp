#include<bits/stdc++.h>
#define fi first
#define se second
using namespace std;
using ll=long long;
using pii=pair<int,int>;
using ull=unsigned long long;
inline void read(int &a){
	a=0;register char c=getchar();bool ff=0;
	while(c<'0'||'9'<c){if(c=='-') ff=1;c=getchar();}
	while('0'<=c&&c<='9'){a=(a<<3)+(a<<1)+(c^48);c=getchar();}
	if(ff) a=-a;
}
const int N=5005,mod=998244353;
int sz[N],son[N],n,psz[N];
ll ans,f[N][N],g[N],h[N],ni[N];
vector<int> e[N];
ll qmi(ll a,ll b){
	ll ans=1;
	while(b){
		if(b&1) ans=ans*a%mod;
		a=a*a%mod;b>>=1;
	}
	return ans;
}
void dfs1(int u,int fa){
	sz[u]=0;son[u]=0;psz[u]=1;
	for(auto v:e[u]) if(v!=fa){
		dfs1(v,u);psz[u]+=psz[v]; 
		if(sz[u]<sz[v]){
			sz[u]=sz[v];
			son[u]=v;
		}
	}
	sz[u]++;
}
void add(ll &a,ll b){
	a+=b;if(a>=mod) a-=mod;
}
void dfs2(int u,int fa){
	if(sz[u]==1){
		f[u][0]=0;f[u][1]=1;
//		printf("!%d\n",u);
		return ;
	}
	for(auto v:e[u]) if(v!=fa) dfs2(v,u);
	int pp=0,ss;
	g[0]=1;
	for(auto v:e[u]) if(v!=fa&&v!=son[u]){
		ss=sz[v];for(int i=0;i<=pp;i++){h[i]=g[i];g[i]=0;}for(int i=pp+1;i<=pp+ss;i++) g[i]=0;
		for(int i=1;i<=ss;i++) for(int j=0;j<=pp;j++) add(g[i+j],f[v][i]*h[j]%mod);
		pp+=ss;
	}
//	printf("%d %d:",u,pp);for(int i=0;i<=pp;i++) printf("%lld ",g[i]);printf("\n");
	ll p=0,w;ss=sz[son[u]];
	for(int i=0;i<=sz[u];i++) f[u][i]=0;
	for(int i=0;i<=ss+pp;i++){h[i]=g[i];g[i]=0;}
	for(int i=1;i<=ss;i++) for(int j=0;j<=pp;j++){
		w=f[son[u]][i]*h[j]%mod;
		add(g[i+j],w);w=w*i%mod*ni[i+j]%mod;
		add(p,w);add(f[u][i+1],w);
	}
	pp+=ss;
//	printf("%d %d:",u,pp);for(int i=0;i<=pp;i++) printf("%lld ",g[i]);printf("\n");
	p=(1-p+mod)%mod;add(ans,psz[son[u]]*p%mod);
//	printf("!%d %lld %d\n",son[u],p,psz[son[u]]);
	int tt,pn,sn;ll nv;
	for(auto v:e[u]) if(v!=fa&&v!=son[u]){
		p=0;ss=sz[v];tt=0;while(f[v][tt]==0) tt++;
		for(int i=tt;i<=pp;i++) h[i-tt]=g[i];
		nv=qmi(f[v][tt],mod-2);pn=pp-ss;sn=ss-tt;
		for(int i=0;i<=pn;i++){
			h[i]=h[i]*nv%mod;
			for(int j=1;j<=sn;j++) add(h[i+j],mod-h[i]*f[v][j+tt]%mod);
		}
//		for(int i=pp;i>=tt;i--) h[i]=h[i-tt];
		for(int i=1;i<=ss;i++) for(int j=0;j<=pn;j++){
			w=f[v][i]*h[j]%mod*i%mod*ni[i+j]%mod;
			add(p,w);add(f[u][i+1],w);
		}
//		printf("%d %d %d:",u,v,pn);for(int i=0;i<=pn;i++) printf("%lld ",h[i]);printf("\n");
		p=(1-p+mod)%mod;add(ans,psz[v]*p%mod);
//		printf("!%d %lld %d\n",v,p,psz[v]);
	}
//	printf("%lld\n",ans);
//	printf("%d(%d):",u,sz[u]);for(int i=0;i<=sz[u];i++) printf("%lld ",f[u][i]);printf("\n");
}
void solve(){
	read(n);for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1;i<=n;i++) ni[i]=qmi(i,mod-2);
	for(int i=1,u,v;i<n;i++){
		read(u);read(v);
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	ans=0;dfs1(1,0);dfs2(1,0);
	printf("%lld\n",ans);
}
int main(){
//	int _=clock();
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int T=1,c;
	read(c);read(T);
	while(T--) solve();
//	cerr<<clock()-_<<'\n';
	return 0;
}
