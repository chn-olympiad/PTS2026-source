#include<bits/stdc++.h>
using namespace std;
const int maxn=5e3+10;
typedef long long ll;
const ll mod=998244353;
typedef vector<ll> vll;
ll qpow(ll a,ll b){
	ll res=1;
	for(;b;a=a*a%mod,b>>=1)
		if(b&1) res=res*a%mod;
	return res;
}
//long long cntans=0;
void divs(vll A,const vll &B,vll &C){
	int n=(int)A.size(),m=(int)B.size();
	//cntans+=1ll*(n-m)*m;
	C.resize(A.size()-B.size()+1);
	ll invm=qpow(B[m-1],mod-2);
	for(int i=n-m;i>=0;i--){
		int p=i+m-1;
		ll k=A[p]*invm%mod;
		for(int j=0;j<=m-1;j++){
			A[i+j]+=mod-B[j]*k%mod;
			if(A[i+j]>=mod) A[i+j]-=mod;
		}
		C[i]=k;
	}
//					printf("C:");
//					for(ll x:C) printf("%lld ",x);
//					printf("\n");
}
ll fac[maxn],ifac[maxn],inv[maxn];
void prepare_fac(){
	int V=5e3+1;fac[0]=ifac[0]=1;
	for(int i=1;i<=V;i++) fac[i]=fac[i-1]*i%mod;
	ifac[V]=qpow(fac[V],mod-2);
	for(int i=V-1;i>=1;i--) ifac[i]=ifac[i+1]*(i+1)%mod;
	for(int i=1;i<=V;i++) inv[i]=ifac[i]*fac[i-1]%mod;
}
int n;
vector<int> ed[maxn];
void link(int u,int v){ed[u].push_back(v);ed[v].push_back(u);}
vll mult(const vll &A,const vll &B){
	//cntans+=1ll*A.size()*B.size();
	vll C(A.size()+B.size()-1,0);
	for(int i=0;i<(int)A.size();i++) for(int j=0;j<(int)B.size();j++)
		C[i+j]+=A[i]*B[j]%mod;
	for(ll &x:C) x%=mod;
//					printf("C:");
//					for(ll x:C) printf("%lld ",x);
//					printf("\n");
	return C;
}
namespace BF{
	ll ans;
	int dep[maxn],sz[maxn];
	vector<ll> f[maxn],am,g[maxn];
	void dfs(int u,int fa){
		int cs=(int)ed[u].size();
		
		dep[u]=1;sz[u]=1;
		for(int i=0;i<cs;i++){
			int v=ed[u][i];
			if(v==fa){
				continue;
			}dfs(v,u);
		}
		
		am.clear();am.push_back(1);
		for(int i=0;i<cs;i++){
			int v=ed[u][i];
			if(v==fa){
				continue;
			}
			dep[u]=max(dep[u],dep[v]+1);
			sz[u]+=sz[v];
			
			am=mult(am,f[v]);
			/*if(v==2){
				printf("vv:%d i:%d sz:%d\n",v,i,(int)pre[i +1].size());
			}*/
		}
		/*printf("nowu:%d\n",u);
				for(int i=0;i<=cs;i++){
					printf("pre %d:",i);
					for(ll x:pre[i]) printf("%lld ",x);
					printf("\n");
				}*/
		
		for(int i=cs-1;i>=0;i--){
			int v=ed[u][i];
			if(v==fa){
				continue;
			}
			divs(am,f[v],g[v]);
			/*if(v==3||v==2){
				printf("v:%d i:%d sz:%d\n",v,i,(int)pre[i-1+1].size());
			}*/
		}
		
		f[u].clear();f[u].resize(dep[u]+1);
		if(cs==1){f[u][1]=1;return ;}
		for(int i=0;i<cs;i++){
			int v=ed[u][i];if(v==fa) continue;
			
			for(int j=1;j<=dep[v];j++)
			for(int s=0;s<(int)g[v].size();s++){
				ll val=f[v][j]*j%mod*inv[s+j]%mod*g[v][s]%mod;
				ll val2=f[v][j]*(1+mod-j*inv[s+j]%mod)%mod*g[v][s]%mod;
				(f[u][j+1]+=val)%=mod;
				(ans+=sz[v]*val2%mod)%=mod;
//				if(sz[v]*val2%mod!=0)
//					printf("ansadd:%lld uvjs:%d %d %d %d\n",sz[v]*val2%mod,u,v,j,s);
			}
		}
	}
	void solve(){
		ans=0;
		dfs(1,0);
				/*for(int u=1;u<=n;u++){
					printf("g %d:",u);
					for(ll x:g[u]) printf("%lld ",x);
					printf("\n");
				}*/
		printf("%lld\n",ans);
	}
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	prepare_fac();
	int C,T;scanf("%d%d",&C,&T);
	while(T--){
		scanf("%d",&n);
		for(int i=1;i<=n;i++) ed[i].clear();
		for(int i=1,u,v;i<=n-1;i++) scanf("%d%d",&u,&v),link(u,v);
		BF::solve();
	}//cerr<<cntans<<endl;
	return 0;
}
