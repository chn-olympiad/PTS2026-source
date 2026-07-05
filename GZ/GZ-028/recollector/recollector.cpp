#include <bits/stdc++.h>

using namespace std;

#define x first
#define y second
#define mp make_pair
#define pb emplace_back
#define upb upper_bound
#define lowb lower_bound
#define siz(x) (int)x.size()
#define gmx(a,b) (a=max(a,b))
#define gmn(a,b) (a=min(a,b))
#define all(x) x.begin(),x.end()
#define fil(a,x) memset(a,x,sizeof(a))
#define ppcnt(x) __builtin_popcount(x)
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)

/*
设 f[u][x] 表示 u 拥有长 x 重链的概率
我可以在刻画重链的过程中刻画出每条边是轻边
如何刻画
我们执行 f'[u][x+y]=f[u][x]*f[v][y]
其中 y>=1，然后我们尝试撤销这一过程
那自然是可以做到的，但是有一个问题在于，撤销 v 的复杂度是 sz[u]*sz[v]
考虑按照子树大小排序
复杂度是 (sz[u]-sz[v])*sz[v]
*/

typedef long long LL;
typedef pair<int,int> PII;
typedef unsigned long long ull;
typedef vector<int> VI;
typedef set<int>::iterator iter;
const int N=5010,MOD=998244353;

int n,ans;
int f[N][N];
int h[N],tmp[N],inv[N];
int sz[N];
VI G[N];

int qmi(int x,int k=MOD-2) {int res=1; while(k) {if(k&1) res=res*1ll*x%MOD; x=x*1ll*x%MOD,k>>=1;} return res;}
void add(int &a,int b) {((a+=b)>=MOD)&&(a-=MOD);}
void dec(int &a,int b) {((a-=b)<0)&&(a+=MOD);}
void mul(int f[],int g[],int n,int m) {
	per(i,n+m,0) {
		int v=0;
		rep(j,max(0,i-n),min(m,i)) add(v,f[i-j]*1ll*g[j]%MOD);
		f[i]=v;
	}
}
void imul(int f[],int g[],int n,int m) { // f->n, g=m
	int p=0; while(p<m && !g[p]) ++p; // 最低非 0 位
	rep(i,0,n) f[i]=f[i+p];
	int inv=qmi(g[p]); m-=p;
	rep(i,0,n) {
		int v=f[i];
		rep(j,1,min(i,m)) dec(v,f[i-j]*1ll*g[j+p]%MOD);
		f[i]=v*1ll*inv%MOD;
	}
}
void dfs(int u,int pa) 
{
	f[u][0]=1,sz[u]=1; int cnt=0;
	for(int v:G[u]) if(v!=pa) dfs(v,u),mul(f[u],f[v],sz[u],sz[v]),sz[u]+=sz[v];
	rep(i,0,sz[u]) h[i]=0,tmp[i]=f[u][i];
	for(int v:G[u]) if(v!=pa) {
		++cnt;
		imul(f[u],f[v],sz[u]-sz[v],sz[v]);
		rep(i,0,sz[u]-sz[v]) if(f[u][i]) rep(j,0,sz[v]) if(f[v][j]) {
			int t=f[u][i]*1ll*f[v][j]%MOD*inv[i+j]%MOD*j%MOD;
			add(h[j+1],t),add(ans,(sz[u]-sz[v]-1)*1ll*t%MOD);
		}
		rep(i,0,sz[u]) f[u][i]=tmp[i];
	}
	if(!cnt) h[1]=1;
	rep(i,0,sz[u]) f[u][i]=h[i];
	// cerr<<u<<' '<<pa<<' '<<ans<<"\n";
}

void solve()
{
	cin>>n; ans=0;
	rep(i,0,N-1) inv[i]=qmi(i);
	rep(i,1,n) G[i].clear(),fil(f[i],0);
	for(int i=1,u,v;i<n;i++) cin>>u>>v,G[u].pb(v),G[v].pb(u);
	dfs(1,0);
	// cerr<<f[2][2]<<' '<<f[3][1]<<' '<<f[1][3]<<' '<<f[1][2]<<' '<<f[1][0]<<"\n";
	cout<<ans<<"\n";
}

int main()
{
	ios::sync_with_stdio(0),cin.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);

	int sid,T; cin>>sid>>T;
	while(T--) solve();

	cerr<<clock()*1.0/CLOCKS_PER_SEC<<"s\n";
	return 0;
}
