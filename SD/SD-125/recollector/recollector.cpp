#if 0
g++ -std=c++14 -pipe -Wall -Wextra $0 -o ${0%.*} $* && ./${0%.*}
exit
#endif
#include<bits/stdc++.h>
#define i64 int64_t
using namespace std;
#define deb(a...) [&](auto...b){char s[]=" , ,"#a;strtok(s,",");((cerr<<strtok(0,",")<<"="<<b<<"; "),...)<<endl;}(__LINE__,a)

const int maxn=5010,mod=998244353;

int n;
basic_string<int>G[maxn];

int inv[maxn];

int siz[maxn],len[maxn],son[maxn];
int f[maxn][maxn];
int g[maxn],h[maxn];

i64 ans;
i64 qpow(i64 a,int n){
	i64 r=1;while(n){if(n&1)(r*=a)%=mod;(a*=a)%=mod;n>>=1;}return r;
}

void dfs(int u){
	siz[u]=1;len[u]=0;son[u]=0;
	for(int v:G[u]){
		G[v].erase(G[v].find(u),1);
		dfs(v);
		siz[u]+=siz[v];
		len[u]=max(len[u],len[v]);
		if(len[v]>len[son[u]])son[u]=v;
	}
	if(!G[u].empty()){
		memset(g,0,sizeof g);g[0]=1;
		int prlen=0;

		auto trs=[&](int v){
			for(int i=prlen;~i;--i){
				int va=g[i];g[i]=0;
				for(int j=0;j<=len[v];++j)
					g[i+j]=(g[i+j]+(i64)va*f[v][j])%mod;
			}
			prlen+=len[v];
		};
		auto trs2=[&](int v,int prl,int*g){

			// deb(v,prl);for(int j=0;j<=prl;++j)deb(j,g[j]);


			for(int j=0;j<=prl;++j)g[j]=(g[j]+mod)%mod;

			for(int i=1;i<=len[v];++i){
				for(int j=0;j<=prl;++j){
					i64 p_sel=(i64)inv[i+j]*i%mod*g[j]%mod*f[v][i]%mod;

					(ans+=(i64)p_sel*(siz[u]-siz[v]-1)%mod) %= mod;

					f[u][i+1]=(f[u][i+1]+p_sel)%mod;
				}
			}
		};

		for(int v:G[u])if(v!=son[u]){
			trs(v);
		}

		trs2(son[u],prlen,g);		
		trs(son[u]);

		// deb(g[0],g[1],g[2]);

		for(int v:G[u])if(v!=son[u]){
			// deb(v);

			int lea=0;while(!f[v][lea])++lea;
			const int iv=qpow(f[v][lea],mod-2);
			// deb(iv);


			memcpy(h,g+lea,(prlen-lea+1)*sizeof h[0]);
			
			// deb(v,lea,iv,h[0],h[1],h[2],prlen);

			for(int i=0;i+lea<=prlen;++i){
				h[i]=(i64)h[i]*iv%mod;
				for(int j=1;j+lea<=len[v];++j){
					h[i+j]=(h[i+j]-(i64)h[i]*f[v][j+lea])%mod;
				}
			}

			trs2(v,prlen-len[v],h);

			// for(int i=1;i<=len[v];++i){
			// 	for(int j=0;j<=prlen-len[v];++j){
			// 		(ans+=(i64)inv[i+j]*i%mod*(siz[u]-siz[v]-1)%mod*
			// 			h[j]%mod*f[v][i]) %= mod;
			// 	}
			// }
		}
	}else{
		f[u][1]=1;
	}

	++len[u];

	// for(int i=1;i<=len[u];++i)deb(u,i,f[u][i]);
}

void sol(){
	memset(f,0,sizeof f);
	cin>>n;
	for(int i=1;i<=n;++i)G[i]={};
	for(int i=1,u,v;i<n;++i)cin>>u>>v,G[u]+=v,G[v]+=u;
	dfs(1);cout<<ans<<'\n';ans=0;
}

signed main(){
	inv[1]=1;for(int i=2;i<maxn;++i)inv[i]=i64(mod-mod/i)*inv[mod%i]%mod;

	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int T;cin>>T>>T;while(T--)sol();
}