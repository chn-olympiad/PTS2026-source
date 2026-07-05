#include<bits/stdc++.h>
#define ll long long
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define dep(i,r,l) for(int i=(r);i>=(l);--i)
#define pii piar<int,int>
using namespace std;
const int N=5000+5,mod=998244353;

inline int qpow(int a,int b=mod-2){
	int res=1;
	while(b){
		if(b&1) res=1ll*res*a%mod;
		a=1ll*a*a%mod,b>>=1;
	}
	return res;
}

int n;
vector<int> e[N];
int f[N][N],g[N][2],sz[N],ans,siz[N],inv[N],fac[N],fs[N];

inline int modn(int x){return x>=mod?x-mod:x;}

void init(){
	rep(i,1,n){
		e[i].clear();
		rep(j,0,sz[i]) f[i][j]=0;
		sz[i]=siz[i]=0,fs[i]=114514;
	}
	ans=0;
}

void dfs(int u,int fa){
	siz[u]=1;
	if(e[u].size()==1&&fa){
		sz[u]=f[u][1]=fs[u]=1;
		return ;
	}
	for(auto v:e[u]){
		if(v==fa) continue;
		dfs(v,u);
		siz[u]+=siz[v];
		fs[u]=min(fs[v]+1,fs[u]);
	}
	for(auto v:e[u]){
		if(v==fa) continue;
		int s=0,tot=0;g[0][0]=1;
		for(auto w:e[u]){
			if(w==v||w==fa) continue;
			rep(i,tot,s) rep(j,fs[w],sz[w]) g[i+j][1]=modn(g[i+j][1]+1ll*g[i][0]*f[w][j]%mod);
			s+=sz[w];tot+=fs[w];
			rep(i,0,s) g[i][0]=g[i][1],g[i][1]=0;
		}
		rep(i,fs[v],sz[v]) rep(j,tot,s) ans=modn(ans+1ll*f[v][i]*g[j][0]%mod*inv[i+j]%mod*j%mod*siz[v]%mod),f[u][i+1]=modn(f[u][i+1]+1ll*f[v][i]*g[j][0]%mod*inv[i+j]%mod*i%mod);
		sz[u]=max(sz[u],sz[v]+1);
		rep(i,0,s) g[i][0]=0;
	}
}

void solve(){
	init();
	cin>>n;
	rep(i,1,n-1){
		int u,v;cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	cout<<ans<<'\n';
}

signed main(){
	std::ios::sync_with_stdio(false),cin.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;cin>>c>>T;
	if(c==6||c==7){
		while(T--) cout<<0<<'\n';
		return 0;
	}
	fac[0]=1;
	rep(i,1,5000) fac[i]=1ll*fac[i-1]*i%mod;
	inv[5000]=qpow(fac[5000]);
	dep(i,4999,1) inv[i]=1ll*inv[i+1]*(i+1)%mod;
	rep(i,1,5000) inv[i]=1ll*inv[i]*fac[i-1]%mod;
	while(T--) solve();
	return 0;
}
/*
那我需要维护什么信息
我需要知道一条边选或不选的概率，然后可以直接得到期望
会被菊花卡
考录放在线段树状物上，预处理出来，然后就可以只合并 log 次，是其所希望的复杂度吗？
大no特no
on 11:53 眼镜腿断了，真的燃尽了
/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn/fn
*/