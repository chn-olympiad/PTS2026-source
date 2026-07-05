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

typedef long long ll;
//typedef int ll;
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

const ll N=1e6+5,M=1e3+5;
ll c,n,m,a[N],b[N],pre[N],suf[N],fl;deque<ll> q,qb;vector<ll> ans;
inline void dfs(deque<ll> q,vector<ll> vec)
{
	if(q.size()==m){if(q==qb) fl=1,ans=vec;return;};deque<ll> q1=q;vector<ll> vec1=vec;
	ll x=q.front();q.pop_front();ll y=q.front();q.pop_front();q.push_back(x^y),vec.pb(1);dfs(q,vec);if(fl) return;
	x=q1.back();q1.pop_back();y=q1.back(),q1.pop_back(),q1.push_front(x^y),vec1.pb(2);dfs(q1,vec1);if(fl) return;
}
inline void solve()
{
	read(n,m);fo(1,i,n) read(a[i]);fo(1,i,m) read(b[i]);
	ll suma=0,sumb=0;fo(1,i,n) suma^=a[i],sumb^=b[i];
	if(suma!=sumb) return printf("No\n"),void();
	if(c<=2)
	{
		fo(1,i,n) q.pb(a[i]);fo(1,i,m) qb.pb(b[i]);
		vector<ll> vec;dfs(q,vec);printf(fl?"Yes\n":"No\n");if(fl){for(ll i:ans) wr(i),pp;pr;}
		fl=0,ans.clear();while(q.size()) q.pop_back();while(qb.size()) qb.pop_back();
	}
	else if(m==1)
	{
		ll sum=0;fo(1,i,n) sum^=a[i];
		if(sum!=b[1]) printf("No\n");
		else{printf("Yes\n");fo(1,i,n-m) wr(1),pp;pr;}
	}
	else if(m==2)
	{
		fo(1,i,n) pre[i]=pre[i-1]^a[i];
		Fo(n,i,1) suf[i]=suf[i+1]^a[i];
		ll fl=0;fo(0,l,n) fo(l+2,r,n+1)
		{
			if(fl) break;ll opt=pre[l]^suf[r];
			if(b[1]!=opt&&b[2]!=opt) continue;
			ll nl=1,nr=n;vector<ll> vec;
			while(nl<l||nr>r)
			{
				while(l-nl+1>=2) nl+=2,vec.pb(1),nr++;
				while(nr-r+1>=2) nr-=2,vec.pb(2),nl--;
			}
			if((nl==l||nr==r)&&(nr<r||nl>l))
			{
				ll len=vec.size();
				if(l==nl) fo(1,i,n-m-len) vec.pb(2);
				if(r==nr) fo(1,i,n-m-len) vec.pb(1);
				if(l==nl&&opt==b[2]) continue;
				if(r==nr&&opt==b[1]) continue; 
				fl=1;printf("Yes\n");
				for(ll i:vec) wr(i),pp;pr;
			}
		}
		if(!fl) printf("No\n");
		fo(0,i,n+1) pre[i]=suf[i]=0;
	}
	else
	{
		printf("Yes\n");
		fo(1,i,n-m) wr(1),pp;pr;
	}
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout); 
	ll t;read(c,t);while(t--) solve();
	return 0;
}
/*
4 1
50 2
183961398 561332822 41228155 124861283 931668387 702635816 217055642 173112480 131482709 830974609 617774064 810800499 259636010 372887509 919087035 496620881 995800963 944451820 734923151 731516321 951542795 49506074 815158708 286045304 268173281 520524303 312520701 769998537 1033705998 686837330 864410449 180352731 384639286 304410293 590523266 1072490554 245189027 31701964 995633962 491170652 858230347 132904064 765029655 410118162 820305086 309761922 881922718 739598910 415815612 845305923
839681275 790133119

*/
