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

#include "perm.h"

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
	while(isdigit(ch)) x=(x<<3)+(x<<1)+(ch^48);x*=t;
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

const ll N=1e6+5;
map<pii,ll> mp;ll m,a[N],vis[N],opt,optt,flag1,flag2;vector<tuple<ll,ll,ll>> vec;
void init(int c,int t)
{
	if(c==9||c==10) opt=1;
	if(c==11||c==12) optt=1;
	if(c<=3||c==13||c==14||c==5||c==6||c==9||c==15||c==16||c==17) flag1=1;
	return;
}
inline ll qry(ll l,ll r)
{
	if(mp.count(mk(l,r))) return mp[mk(l,r)];
	return mp[mk(l,r)]=query(l-1,r-1);
}
inline ll get(){while(m>=0&&vis[m]) m--;if(m>=0) vis[m]=1;return m;}
std::vector<int> perm2(int n)
{
	ll l=1,r=n;m=n-1;
	if(!opt)
	{
		while(l<r)
		{
			ll mid=l+r>>1;
			if(qry(1,mid)) r=mid;
			else l=mid+1;
		}
	}else l=r=1;
	vec.pb(tuple<ll,ll,ll>{l,r,1});a[l]=0;vis[0]=1;
	ll nw=1;while(l>1||r<n)
	{
		if(qry(l,n)>nw)
		{
			ll L=r+1,R=n;
			while(L<R)
			{
				ll mid=L+R>>1;
				if(qry(l,mid)>nw) R=mid;
				else L=mid+1;
			}r=R,a[r]=nw,vis[nw]=1,nw=qry(l,r),vec.pb(tuple<ll,ll,ll>{l,r,nw});
		}
		else
		{
			ll L=1,R=l-1;
			while(L<R)
			{
				ll mid=L+R+1>>1;
				if(qry(mid,r)>nw) L=mid;
				else R=mid-1;
			}l=L,a[l]=nw,vis[nw]=1,nw=qry(l,r),vec.pb(tuple<ll,ll,ll>{l,r,nw});
		}
	}
	ll nl=1,nr=n,nx=n-1,x;vector<ll> ans;reverse(all(vec));
	for(tuple<ll,ll,ll> i:vec)
	{
		tie(l,r,x)=i;
		fo(nl+1,i,l-1)
		{
			while(nx>=0&&vis[nx]) nx--;
			if(x+1>=nx) a[i]=get();
			else a[i]=nx,vis[nx]=1;
		}
		fo(r+1,i,nr-1)
		{
			while(nx>=0&&vis[nx]) nx--;
			if(x+1>=nx) a[i]=get();
			else a[i]=nx,vis[nx]=1;
		}
		nl=l,nr=r,nx=x-1;
	}
	fo(1,i,n) ans.pb(a[i]),vis[a[i]]=0,a[i]=0;vec.clear(),mp.clear();m=0;
	return ans;
}
std::vector<int> perm1(int n)
{
	ll l=1,r=n;m=n-1;fo(1,i,n) a[i]=-1;mp[mk(1,n)]=n;ll poss=n/2;
	if(!opt)
	{
		if(qry(1,poss))
		{
			r=poss;
			while(l<r)
			{
				ll mid=l+r+1>>1;
				if(qry(mid,n)) l=mid;
				else r=mid-1;
			}
		}
		else
		{
			l=poss+1;
			while(l<r)
			{
				ll mid=l+r>>1;
				if(qry(1,mid)) r=mid;
				else l=mid+1;
			}
		}
	}else l=r=1;a[l]=0;vis[0]=1;ll pos0=l;
	ll nw=qry(1,pos0);while(r<n)
	{
		ll L=r+1,R=n;
		if(optt) R=L;
		while(L<R)
		{
			ll mid=L+R>>1;
			if(qry(1,mid)>nw) R=mid;
			else L=mid+1;
		}r=R,a[r]=nw,vis[nw]=1;nw=qry(1,r);
	}
	nw=qry(pos0,n);
	while(l>1)
	{
		ll L=1,R=l-1;
		if(optt) L=R;
		while(L<R)
		{
			ll mid=L+R+1>>1;
			if(qry(mid,n)>nw) L=mid;
			else R=mid-1;
		}l=L,a[l]=nw,vis[nw]=1;nw=qry(l,n);
	}
	l=1,r=n;ll nl=2,nr=n-1,nx=n-1,x;vector<ll> ans;
	while(l<pos0||r>pos0)
	{
		while(a[nl]==-1) ++nl;
		while(a[nr]==-1) --nr;
		if((l<pos0&&a[nl]>a[nr])||r<=pos0)
		{
			ll nw=qry(nl,n),nww=qry(l,n);
			fo(l+1,i,nl-1) if(a[i]==-1)
			{
				while(nw<nww&&vis[nw]) ++nw;
				if(nw<nww) a[i]=nw,vis[nw]=1;
				else a[i]=get();
			}l=nl,nl=l+1;
		}
		else if(r>pos0)
		{
			ll nw=qry(1,nr),nww=qry(1,r);
			fo(nr+1,i,r-1) if(a[i]==-1)
			{
				while(nw<nww&&vis[nw]) ++nw;
				if(nw<nww) a[i]=nw,vis[nw]=1;
				else a[i]=get();
			}r=nr,nr=r-1;			
		}
	}
	fo(1,i,n) ans.pb(a[i]),vis[a[i]]=0,a[i]=0;vec.clear(),mp.clear();m=0;
	return ans;
}
std::vector<int> perm(int n)
{
	if(flag1) return perm2(n);
	else return perm1(n);
}
