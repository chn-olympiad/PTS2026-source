#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define INF 0x3f3f3f3f3f3f3f3f
#define pr putchar('\n')
#define pp putchar(' ')
#define fo(a,i,b) for(ll i=(a);i<=(b);++i)
#define Fo(a,i,b) for(ll i=(a);i>=(b);--i)
#define pb push_back
#define bct __builtin_popcount
#define gb(x,i) ((x>>i)&1)
#define lowbit(x) (x&(-x))
#define IT iterator
#define all(x) x.begin(),x.end()
#define IOS ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)

using namespace std;

//typedef long long ll;
typedef int ll;
//typedef __int128 ll;

const ll mod=998244353;
template <class T> inline void read(T &x)
{
	x=0;int t=1;char ch=getchar();while(!isdigit(ch)){if(ch=='-') t=-t;ch=getchar();}
	while(isdigit(ch)) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();x*=t;
}
template <class T> inline void wr(T x)
{
	if(x<0) putchar('-'),x=-x;int buf[22],top=0;while(x) buf[++top]=x%10,x/=10;
	if(!top) buf[++top]=0;while(top) putchar(buf[top--]^'0');
}
template <class T> inline bool ckmx(T &x,T y){return x<y?x=y,1:0;}
template <class T> inline bool ckmn(T &x,T y){return x>y?x=y,1:0;}
template <class T> inline void _A(T &x,T y){x=(x+y>=mod?x+y-mod:x+y);}
template <class T> inline void _M(T &x,T y){x=1ll*x*y%mod;}
template <class T> inline T A_(T x,T y){return (x+y>=mod?x+y-mod:x+y);}
template <class T> inline T M_(T x,T y){return 1ll*x*y%mod;}

template <class T,class ...A> inline void read(T &x,A &...a){read(x),read(a...);}
template <class T,class ...A> inline bool ckmx(T &x,T y,A ...a){return ckmx(x,y)|ckmx(x,a...);}
template <class T,class ...A> inline bool ckmn(T &x,T y,A ...a){return ckmn(x,y)|ckmn(x,a...);}
template <class T,class ...A> inline void _A(T &x,T y,A ...a){_A(x,y),_A(x,a...);}
template <class T,class ...A> inline void _M(T &x,T y,A ...a){_M(x,y),_M(x,a...);}
template <class T,class ...A> inline T A_(T x,T y,A ...a){return A_(A_(x,y),a...);}
template <class T,class ...A> inline T M_(T x,T y,A ...a){return M_(M_(x,y),a...);}

const ll N=5e3+5,M=1e3+5;
ll n,u,v,f[N][N],g1[N][N],g2[N][N],pre[N],suf[N],g[N],siz[N],dep[N],mdep[N],inv[N],ans,nw;vector<ll> G[N];
/*
f(i,j) 到 i 节点，重链长 j 的概率 
g(x,i) 在 x 点,l_y 的和为 i 的概率 
*/
inline ll qpow(ll a,ll b){return !b?1:M_(qpow(M_(a,a),b>>1),(b&1)?a:1);}
inline void dfs(ll x,ll fa)
{
	dep[x]=dep[fa]+1,siz[x]=1,mdep[x]=1;if(G[x].size()==1&&(n==1||x!=1)) return f[x][1]=1,void();
	vector<ll> vec;for(ll y:G[x]) if(y!=fa) vec.pb(y),dfs(y,x),siz[x]+=siz[y],ckmx(mdep[x],mdep[y]+1);G[x]=vec;
	fo(0,i,siz[x]) g1[0][i]=g2[G[x].size()][i]=g[i]=0;g1[0][0]=g2[G[x].size()][0]=1;pre[0]=suf[G[x].size()]=0;
	nw=0;fo(0,i,G[x].size()-1)
	{
		ll y=G[x][i];if(y==fa)continue;
		fo(0,j,nw) fo(1,k,mdep[y]) _A(g1[i+1][j+k],M_(g1[i][j],f[y][k]));
		nw+=mdep[y];pre[i+1]=pre[i]+mdep[y];
	}
	nw=0;Fo(G[x].size()-1,i,0)
	{
		ll y=G[x][i];if(y==fa)continue;
		fo(0,j,nw) fo(1,k,mdep[y]) _A(g2[i][j+k],M_(g2[i+1][j],f[y][k]));
		nw+=mdep[y];suf[i]=suf[i+1]+mdep[y];
	}
	if(G[x].size()) fo(0,id,G[x].size()-1)
	{
		ll y=G[x][id];fo(0,i,nw-mdep[y]) g[i]=0;
		fo(0,i,pre[id]) fo(0,j,suf[id+1]) _A(g[i+j],M_(g1[id][i],g2[id+1][j]));
		fo(0,i,nw-mdep[y]) fo(1,j,mdep[y]) 
			_A(ans,M_(siz[x]-siz[y]-1,f[y][j],g[i],j,inv[i+j])),
			_A(f[x][j+1],M_(f[y][j],g[i],j,inv[i+j]));
	}
	fo(0,i,G[x].size()) fo(0,j,nw) g1[i][j]=g2[i][j]=0;
}
inline void solve()
{
	read(n);fo(1,i,n-1) read(u,v),G[u].pb(v),G[v].pb(u);
	fo(1,i,n) inv[i]=qpow(i,mod-2);dfs(1,0),wr(ans),pr;
	fo(0,i,n+1) fo(0,j,n+1) siz[i]=dep[i]=mdep[i]=f[i][j]=g1[i][j]=g2[i][j]=g[j]=pre[j]=suf[j]=0,G[i].clear();ans=0;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ll c,t;read(c,t);while(t--) solve(); 
	return 0;
}
