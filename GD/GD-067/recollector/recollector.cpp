#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5005;
const int mod=998244353;
inline void add(int &x,ll y){ x=(x+y)%mod; }
inline int qpow(ll x,int y=mod-2){
	ll r=1;
	for(;y;x=x*x%mod,y>>=1) if(y&1) r=r*x%mod;
	return r;
}
int inv[N];
void init_inv(){ for(int i=1;i<N;i++) inv[i]=qpow(i); }
int n;
vector<int> g[N];
int f[N][N];
int ht[N],siz[N];
int ans;
void dfs(int u,int fa){
	int hson=0;
	ht[u]=1; siz[u]=1;
	for(int v:g[u]) if(v!=fa){
		dfs(v,u);
		if(ht[v]+1>ht[u]) hson=v,ht[u]=ht[v]+1;
		siz[u]+=siz[v];
	}
	if(!hson){ f[u][1]=1; return; }
	static int ps[N],tmp[N]; int hs=0;
	auto mul=[&](int* a,int h){
		// printf("mul %d\n",h);
		// a[1..h] *-> tmp
		memset(tmp,0,sizeof(tmp));
		for(int i=0;i<=hs;i++){
			for(int j=1;j<=h;j++){
				add(tmp[i+j],(ll)ps[i]*a[j]);
			}
		}
		hs+=h;
		memcpy(ps,tmp,(hs+1)*sizeof(int));
	};
	auto div=[&](int* a,int h){
		// printf("div %d\n",h);
		// for(int i=0;i<=hs;i++) printf("%d ",ps[i]); puts("");
		// for(int i=0;i<=h;i++) printf("%d ",a[i]); puts("");
		memset(tmp,0,(hs+1)*sizeof(int));
		hs-=h;
		while(h>0&&!a[h]) h--;
		assert(h);
		int inva=qpow(a[h]);
		for(int i=hs;i>=0;i--){
			int s=ps[i+h];
			for(int j=1;j<h;j++){
				add(s,(ll)tmp[i+h-j]*(mod-a[j]));
			}
			tmp[i]=(ll)s*inva%mod;
		}
		memcpy(ps,tmp,(hs+1)*sizeof(int));
		// for(int i=0;i<=hs;i++) printf("%d ",ps[i]); puts("");
	};
	// puts("clear");
	memset(ps,0,sizeof(ps)); ps[0]=1; hs=0;
	memset(f[u],0,sizeof(f[u]));
	for(int v:g[u]) if(v!=fa&&v!=hson) mul(f[v],ht[v]);
	int phson=0;
	for(int i=1;i<=ht[hson];i++){
		for(int j=0;j<=hs;j++){
			// printf("%d %d\n",i,j);
			int p=(ll)f[hson][i]*ps[j]%mod*i%mod*inv[i+j]%mod;
			add(f[u][i+1],p);
			add(phson,p);
		}
	}
	// printf("%d: ",u); for(int i=1;i<=ht[u];i++) printf("%d ",f[u][i]); puts("");
	add(ans,(ll)(mod+1-phson)*siz[hson]);
	// puts("clear");
	memset(ps,0,sizeof(ps)); ps[0]=1; hs=0;
	mul(f[hson],ht[hson]);
	for(int v:g[u]) if(v!=fa&&v!=hson) mul(f[v],ht[v]);
	for(int v:g[u]) if(v!=fa&&v!=hson){
		div(f[v],ht[v]);
		int pv=0;
		for(int i=1;i<=ht[v];i++){
			for(int j=0;j<=hs;j++){
				int p=(ll)f[v][i]*ps[j]%mod*i%mod*inv[i+j]%mod;
				// printf("p %d %d %d: %d\n",v,i,j,p);
				add(f[u][i+1],p);
				add(pv,p);
			}
		}
		mul(f[v],ht[v]);
		add(ans,(ll)(mod+1-pv)*siz[v]);
	}
	// printf("%d: ",u); for(int i=1;i<=ht[u];i++) printf("%d ",f[u][i]); puts("");
}
void solve(){
	init_inv();
	scanf("%d",&n);
	for(int i=1;i<=n;i++) g[i].clear();
	if(n==1){
		puts("0");
		return;
	}
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		g[u].push_back(v);
		g[v].push_back(u);
	}
	ans=0;
	dfs(1,1);
	printf("%d\n",ans);
}
int main(){
#ifndef LCH
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
#endif
	int tc;
	scanf("%*d%d",&tc);
	// printf("tc = %d\n",tc);
	while(tc--){
		solve();
	}
}