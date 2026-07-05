#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/hash_policy.hpp>
#define IOS ios::sync_with_stdio(false)
#define PY puts("Yes")
#define PN puts("No")
#define PW puts("-1")
#define P0 puts("0")
#define P__ puts("")
#define PU puts("--------------------")
#define rep(a,b,c) for(int a=(b);a<=(c);++a)
#define per(a,b,c) for(int a=(b);a>=(c);--a)
#define reprange(a,b,c,d) for(int a=(b);a<=(c);a+=(d))
#define perrange(a,b,c,d) for(int a=(b);a>=(c);a-=(d))
#define graph(i,j,k,l) for(int i=k[j];i;i=l[i].nxt)
#define deb(val) cerr<<#val<<'='<<val<<' '
#define debl(val) cerr<<#val<<'='<<val<<'\n'
#define mp make_pair
#define fi first
#define se second
#define pb emplace_back
#define il inline
#define pc putchar
#define un using namespace
#define popc __builtin_popcountll
#define mem(x,y) memset(x,y,sizeof x)
#define all(x) x.begin(),x.end()
#define lowb lower_bound
#define uppb upper_bound
#define lson(p) ((p)<<1)
#define rson(p) ((p)<<1|1)
#define lowbit(p) ((p)&-(p))
//#define double long double
#define int long long
//#define int __int128
using namespace std;
using namespace __gnu_pbds;
using pii=pair<int,int>;
using i64=long long;
using u64=unsigned long long;
using i128=__int128;
template<typename T1,typename T2>inline bool ckmx(T1 &x,T2 y){return x>=y?0:(x=y,1);}
template<typename T1,typename T2>inline bool ckmn(T1 &x,T2 y){return x<=y?0:(x=y,1);}
inline auto rd(){
	int _x=0,_f=1;char _ch=getchar();
	while(_ch<'0'||_ch>'9'){if(_ch=='-')_f=-1;_ch=getchar();}
	while(_ch>='0'&&_ch<='9'){_x=(_x<<1)+(_x<<3)+(_ch^48);_ch=getchar();}return _x*_f;
}
template<typename T>inline void write(T _x,char _ch='\n'){
	if(_x<0)putchar('-'),_x=-_x;
	int _y=0;static char _z[40];
	while(_x||!_y)_z[_y++]=_x%10+48,_x/=10;
	while(_y--)putchar(_z[_y]);if(_ch)putchar(_ch);
}
bool Mbg;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
const int mod=998244353;
template<typename T1,typename T2>inline void adder(T1 &x,T2 y){x+=y,(x>=mod)&&(x-=mod);}
template<typename T1,typename T2>inline void suber(T1 &x,T2 y){x-=y,(x<0)&&(x+=mod);}
const int maxn=5e3+5,inf=0x3f3f3f3f,Inf=0x7fffffff;
const i64 llinf=0x3f3f3f3f3f3f3f3f;
int ID;
int n;
vector<int>G[maxn];
int inv[maxn];
int f[maxn][maxn],g[maxn][2],h[maxn][2],dp[maxn][2];
int len[maxn],siz[maxn];
int ans;
int dep[maxn],fa[maxn];
bool vis[maxn][maxn];
void dfs0(int x,int y){
	len[x]=1,fa[x]=y,siz[x]=1,dep[x]=dep[y]+1;
	for(int u:G[x])if(u^y)dfs0(u,x),ckmx(len[x],len[u]+1),siz[x]+=siz[u];
}
void dfs1(int x,int y,int r){
	bool ok=1;
	for(int u:G[x])if(u^y)dfs1(u,x,r),ok=0;
	if(ok)vis[r][dep[x]-dep[r]+1]=1;
}
void dfs(int x,int y){
	bool ok=1;
	for(int u:G[x])if(u^y)dfs(u,x),ok=0;
	if(ok)return f[x][1]=1,void();
	rep(i,0,len[x])f[x][i]=0;
	rep(i,1,len[x])if(vis[x][i]){
		int sum=0;
		g[0][0]=1;
		for(int u:G[x])if(u^y){
			rep(j,0,sum)rep(o,0,1)dp[j][o]=g[j][o];
			rep(j,0,sum+len[u])rep(o,0,1)g[j][o]=0;
			rep(k,1,len[u])if(f[u][k])rep(j,0,sum){
				rep(o,0,1)adder(g[j+k][o],dp[j][o]*f[u][k]%mod);
				if(k==i-1)adder(g[j+k][1],dp[j][0]*f[u][k]%mod);
			}
			sum+=len[u];
		}
		f[x][i]=0;
		rep(j,i-1,sum)adder(f[x][i],g[j][1]*(i-1)%mod*inv[j]%mod);
	}
	int sum=0;
	g[0][0]=1;
	for(int u:G[x])if(u^y){
		rep(j,0,sum)rep(o,0,1)dp[j][o]=g[j][o];
		rep(j,0,sum+len[u])rep(o,0,1)g[j][o]=0;
		rep(k,1,len[u])if(f[u][k])rep(j,0,sum){
			rep(o,0,1)adder(g[j+k][o],dp[j][o]*f[u][k]%mod);
			adder(g[j+k][1],dp[j][0]*f[u][k]%mod*k%mod*siz[u]%mod);
		}
		sum+=len[u];
	}
	rep(j,0,sum)adder(ans,g[j][1]*inv[j]%mod);
}
inline void solve_the_problem(){
	n=rd();
	rep(i,1,n)G[i].clear();
	rep(i,1,n)rep(j,1,n)vis[i][j]=0;
	inv[1]=1;rep(i,2,n)inv[i]=inv[mod%i]*(mod-mod/i)%mod;
	rep(i,2,n){
		int x=rd(),y=rd();
		G[x].pb(y),G[y].pb(x);
	}
	dfs0(1,0);
	rep(i,1,n)dfs1(i,fa[i],i);
	ans=0;
	dfs(1,0);
	int tot=0;
	rep(i,1,n)adder(tot,dep[i]);
	suber(tot,n);
	write((tot+mod-ans)%mod);
}
bool Med;
signed main(){
	freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
//	freopen("recollector7.in","r",stdin);freopen("out.out","w",stdout);
	fprintf(stderr,"%.3lfMB\n",(&Mbg-&Med)/1048576.0);
	ID=rd();int _=rd();
	rep(__,1,_)solve_the_problem();
}
/*

*/

