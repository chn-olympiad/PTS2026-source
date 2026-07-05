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
template <class T> inline void _M(T &x,T y){x=x*y%mod;}
template <class T> inline T A_(T x,T y){return (x+y>=mod?x+y-mod:x+y);}
template <class T> inline T M_(T x,T y){return x*y%mod;}

template <class T,class ...A> inline void read(T &x,A &...a){read(x),read(a...);}
template <class T,class ...A> inline bool ckmx(T &x,T y,A ...a){return ckmx(x,y)|ckmx(x,a...);}
template <class T,class ...A> inline bool ckmn(T &x,T y,A ...a){return ckmn(x,y)|ckmn(x,a...);}
template <class T,class ...A> inline void _A(T &x,T y,A ...a){_A(x,y),_A(x,a...);}
template <class T,class ...A> inline void _M(T &x,T y,A ...a){_M(x,y),_M(x,a...);}
template <class T,class ...A> inline T A_(T x,T y,A ...a){return A_(A_(x,y),a...);}
template <class T,class ...A> inline T M_(T x,T y,A ...a){return M_(M_(x,y),a...);}
bool ST; 
const ll N=2.1e3+5,M=505;
ll c,n,k,f[N],g[N],dp[N][N][2];tuple<ll,ll,ll,ll> dp1[N][N][2];string s;
inline void solve1()
{
	fo(1,len,15) fo(0,S,(1<<len)-1)
	{
		string T;fo(0,i,len-1) T+=char('0'+gb(S,i));
		ll fl1=0,fl2=0;fo(0,i,len-1){string t="";fo(i,j,len-1){t+=T[j];if(t==s) fl1=1;if(t<s) fl2++;}}
		if(fl2==k&&fl1) return cout<<T<<'\n',void();
	}printf("Impossible\n");
}
inline ll get(ll k){return (k+max(0,k-(n-1))+1)*min(k,n-1)/2;}
inline void solve2()
{
	fo(0,i,2000) f[i]=inf;fo(n,i,2000) if(get(i)<=2000) f[get(i)]=i,g[get(i)]=i;ll opt;
	fo(0,i,2000) fo(0,j,2000) if((opt=get(j))<=i)
		if(f[i-opt]+1+j<f[i]) f[i]=f[i-opt]+1+j,g[i]=j;
	if(f[k]==inf) return printf("Impossible\n"),void();vector<ll> vec;
	ll nw=k;while(nw){fo(1,i,g[nw]) vec.pb(0);nw-=get(g[nw]);if(nw) vec.pb(1);}
	for(ll i:vec) wr(i);pr;
}
inline void solve3()
{
	fo(0,i,2100) fo(0,j,2100) fo(0,k,1) dp[i][j][k]=inf;dp[0][0][0]=0;
	fo(0,i,k) fo(0,j,2100) fo(0,ck,1) if(dp[i][j][ck]!=inf) fo(0,x,100) 
	{
		if(j*x>k-i) break;
		ll kk=ck|(x>=n),opt=get(x)+j*(x+1),jj=j+min(x+1,n);
		if(i+opt<=k&&dp[i][j][ck]+x+1<dp[i+opt][jj][kk]) 
			dp[i+opt][jj][kk]=dp[i][j][ck]+x+1,
			dp1[i+opt][jj][kk]=tuple<ll,ll,ll,ll>{i,j,ck,x};
	}ll mn=inf;fo(0,j,2100) ckmn(mn,dp[k][j][1]);
	if(mn==inf) return printf("Impossible\n"),void();
	fo(0,jj,2100)
	{
		if(dp[k][jj][1]!=mn) continue;
		vector<ll> vec;ll i=k,j=jj,ck=1,x=0;while(i||j){tie(i,j,ck,x)=dp1[i][j][ck];fo(1,i,x) vec.pb(1);if(i||j) vec.pb(0);}
		reverse(all(vec));for(ll i:vec) wr(i);pr;return;
	}
}
inline void solve()
{
	read(n,k);cin>>s;
	if(c<=3) return solve1();
	else if(c<=6) return solve2();
	else if(c<=9) return solve3();
	printf("Impossbible\n");
	
}
bool ED;
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ll t;read(c,t);
	while(t--) solve();
	return 0;
}
/*
7 1
1 1997
1
*/

