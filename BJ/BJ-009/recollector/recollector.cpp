#include<bits/stdc++.h>
#define ll long long
#define uint unsigned
#define ull unsigned long long
#define pb push_back
#define fi first
#define se second
#define mkp make_pair
#define pii pair<int,int>
#define F(i,a,b) for(int i=(a),i##end=(b);i<=i##end;++i)
#define dF(i,a,b) for(int i=(a),i##end=(b);i>=i##end;--i)
#define all(x) x.begin(),x.end()
#define SZ(x) ((int)x.size())
#define inf 1000000000
#define infll 1000000000000000000ll
using namespace std;
void fre(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
}
template<typename T>inline void chkmax(T&x,const T&y){ x=max(x,y); }
template<typename T>inline void chkmin(T&x,const T&y){ x=min(x,y); }
bool ST;
const int maxn=5005,mod=998244353;
inline int qpow(int x,ll y){ int res=1;for(;y;y>>=1,x=1ull*x*x%mod)if(y&1)res=1ull*res*x%mod;return res; }
inline int add(int x,int y){ return x+y>=mod?x+y-mod:x+y; }
inline int sub(int x,int y){ return x>=y?x-y:x+mod-y; }
inline void inc(int&x,int y){ x=x+y>=mod?x+y-mod:x+y; }
inline void dec(int&x,int y){ x=x>=y?x-y:x+mod-y; }
int testid,n,inv[maxn];
vector<int>g[maxn];
int f[maxn][maxn],siz[maxn],fa[maxn],dfn[maxn],tim;
void dfs0(int u){
	siz[u]=1,dfn[++tim]=u;
	F(i,0,SZ(g[u])-1)if(g[u][i]==fa[u]){g[u].erase(g[u].begin()+i);break; }
	for(int&v:g[u])fa[v]=u,dfs0(v),siz[u]+=siz[v];
}
int dp[maxn],coef[maxn];
void solve(){
	cin>>n,tim=0;
	F(i,1,n)g[i].clear(),inv[i]=qpow(i,mod-2);
	memset(f,0,sizeof f);
	F(i,1,n-1){ int u,v;cin>>u>>v,g[u].push_back(v),g[v].push_back(u); }
	dfs0(1);
	int ans=0;
	dF(_,n,1){
		const int u=dfn[_];
		if(g[u].empty()){
			f[u][1]=1;
			continue;
		}
		memset(dp,0,sizeof dp),dp[0]=1;
		int sum=0;
		for(int&v:g[u]){
			dF(i,sum,0)if(dp[i]){
				F(j,1,siz[v])if(f[v][j])inc(dp[i+j],1ull*f[v][j]*dp[i]%mod);
				dp[i]=0;
			}
			sum+=siz[v];
		}
		for(int&v:g[u]){
			vector<int>vec;
			F(j,1,siz[v])if(f[v][j])vec.push_back(j);
			memset(coef,0,sizeof coef);
			F(i,0,sum)coef[i]=dp[i];
			const int idp=qpow(f[v][vec[0]],mod-2);
			F(i,0,sum)if(coef[i]){
				int pos=i-vec[0];
				coef[pos]=1ull*idp*coef[i]%mod;
				for(int&j:vec)
				 	dec(coef[pos+j],1ull*coef[pos]*f[v][j]%mod);
			}
			F(s,0,sum){
				const int val=coef[s];
				if(!val)continue;
				for(int&j:vec){
					int p=1ull*val*f[v][j]%mod*inv[s+j]%mod;
					inc(f[u][j+1],1ull*p*j%mod);
					inc(ans,1ull*p*s%mod*siz[v]%mod);
				}
			}
		}
	}
	cout<<ans<<'\n';
}
bool ED;
signed main(){
	fre(),ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int zsy=1;cin>>testid>>zsy;
	F(_,1,zsy)solve();
	// cerr<<"time used: "<<((double)clock()/CLOCKS_PER_SEC)<<endl;
	// cerr<<"memory used: "<<(abs(&ST-&ED)/1024.0/1024.0)<<"MiB"<<endl;
}
// g++ A.cpp -o a -std=c++14 -O2