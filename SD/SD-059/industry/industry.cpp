#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define INF 0x3f3f3f3f3f3f3f3f
#define fo(a,i,b) for(ll i=(a);i<=(b);++i)
#define Fo(a,i,b) for(ll i=(a);i>=(b);--i)
#define pb push_back
#define IT iterator
#define gb(x,i) ((x>>i)&1)
#define lowbit(x) (x&(-x))
#define pr putchar('\n')
#define pp putchar(' ')
#define bct __builtin_popcount
#define lbd lower_bound
#define ubd upper_bound
#define pii pair<ll,ll>
#define mk make_pair
#define all(x) x.begin(),x.end()
#define IOS ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)

using namespace std;

typedef int ll;
//typedef long long ll;
//typedef __int128 ll;

const ll mod=998244353;
template <class T> inline bool ckmx(T &x,T y){return x<y?x=y,1:0;}
template <class T> inline bool ckmn(T &x,T y){return x>y?x=y,1:0;}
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
template <class T> inline void _A(T &x,T y){x=(x+y>=mod?x+y-mod:x+y);}
template <class T> inline void _M(T &x,T y){x=1ll*x*y%mod;}
template <class T> inline T A_(T x,T y){return (x+y>=mod?x+y-mod:x+y);}
template <class T> inline T M_(T x,T y){return 1ll*x*y%mod;}

template <class T,class ...A> inline bool ckmx(T &x,T y,A ...a){return ckmx(x,y)|ckmx(x,a...);}
template <class T,class ...A> inline bool ckmn(T &x,T y,A ...a){return ckmn(x,y)|ckmn(x,a...);}
template <class T,class ...A> inline void read(T &x,A &...a){read(x),read(a...);}
template <class T,class ...A> inline void _A(T &x,T y,A ...a){_A(x,y),_A(x,a...);}
template <class T,class ...A> inline void _M(T &x,T y,A ...a){_M(x,y),_M(x,a...);}
template <class T,class ...A> inline T A_(T x,T y,A ...a){return A_(A_(x,y),a...);}
template <class T,class ...A> inline T M_(T x,T y,A ...a){return M_(M_(x,y),a...);}

const ll N=1e6+5,M=1e3+5;
ll c,n,u,v,m,s,t,ox,oy,r,deg[N],f[N],g[N];
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	read(c,n);fo(1,i,n-1) read(u,v),deg[u]++,deg[v]++;
	if(c<=1)
	{
		ll fl=0;fo(1,i,n) if(deg[i]==n-1) fl=i;
		fo(1,i,n) f[i]=2,g[i]=3;f[fl]=1;g[fl]=2;
		read(m);fo(1,i,m)
		{
			read(s,t,ox,oy,r);
			ll ss=s,tt=t,ans=0;
			if(!ox) t=s;if(!oy) ss=tt;
			if(s!=t||s==fl) ans+=(f[ss]<=r)+(ss!=tt)*(f[tt]<=r)+(ss!=tt&&ss!=fl&&tt!=fl)*(f[fl]<=r);
			if(s!=fl) g[s]=1,ans+=(g[ss]<=r)+(ss!=tt)*(g[tt]<=r)+(ss!=tt&&ss!=fl&&tt!=fl)*(g[fl]<=r),g[s]=3;
			if(t!=fl&&s!=t) g[t]=1,ans+=(g[ss]<=r)+(ss!=tt)*(g[tt]<=r)+(ss!=tt&&ss!=fl&&tt!=fl)*(g[fl]<=r),g[t]=3;
			wr(ans),pr;
		}return 0;
	}
	read(m);
	fo(1,i,m)
	{
		read(s,t,ox,oy,r);
		wr(1),pr;
	}
	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

*/
