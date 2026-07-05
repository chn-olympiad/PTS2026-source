#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
typedef long double ld;
#define freop(s) freopen(s".in","r",stdin);freopen(s".out","w",stdout)
#define re register
#define endl '\n'
#define inf 0x7f7f7f7f
#define lb(x) ((x)&-(x))
#define pii pair<int,int>
#define fir first
#define sec second
#define mkp make_pair
const int N=1e5+1;
int C,T,tot,n,le[N],ri[N],id[N],nl,nr,nw;
unordered_map<ll,int> mp;
vector<int> ans;

class Segment_Tree{
	#define ls (u<<1)
	#define rs (u<<1|1)
	int dx;bool mn[N];
	inline void pushup(int u){mn[u]=mn[ls]|mn[rs];}
	void change(int u=1,int l=1,int r=n){
		if(l==r){mn[u]=0;return ;}
		int mid=l+r>>1;
		if(dx<=mid) change(ls,l,mid);
		else change(rs,mid+1,r);
		pushup(u);
	}
	int ask(int u=1,int l=1,int r=n){
		if(!mn[u]) return -1;
		if(l==r) return l-1;
		int mid=l+r>>1;
		if(dx<=mid){
			int t=ask(ls,l,mid);
			if(~t) return t;
		}
		return ask(rs,mid+1,r);
	}
	public:
	inline void init(int u=1,int l=1,int r=n){
		if(l^r){
			int mid=l+r>>1;
			init(ls,l,mid),
			init(rs,mid+1,r),
			pushup(u);
		}else mn[u]=1;
	}
	inline void cg(int x){dx=x+1,change();}
	inline int qy(int x){dx=x+1;return ask();}
}sgt;

inline int qey(int l,int r){
	if(l>r) swap(l,r);
	if(l<0||r>=n) return 0;
	ll t=l*1e9+r;
	if(mp[t]) return mp[t];
	return mp[t]=query(l,r);
}
inline void solve(int x){
	int t1=qey(0,nr),t2,l,r,mid,ans;
	t2=qey(nl,n-1);
	if(t1>x&&t2>x){le[x]=nl,ri[x]=nr;return ;}
	if(t1>x){
		l=0,r=nr,mid;
		while(l<=r){
			mid=l+r>>1;
			if(qey(mid,nr)>x) l=mid+1,ans=mid;
			else r=mid-1;
		}
	}else{
		l=nl,r=n-1,mid;
		while(l<=r){
			mid=l+r>>1;
			if(qey(nl,mid)>x) r=mid-1,ans=mid;
			else l=mid+1;
		}
	}
	nl=min(nl,ans),nr=max(nr,ans),
	le[x]=ans,ri[x]=ans;
}
bool cmp(int x,int y){
	if(ri[x]^ri[y]) return (ri[x]<ri[y]);
	if(le[x]^le[y]) return (le[x]<le[y]);
	return (x<y);
}
void init(int c,int t){C=c,T=t;}
inline void defi(int x){n=x;}
vector<int> perm(int n){
	nw=nl=nr=0,defi(n),sgt.init(),
	ans.clear(),ans.resize(n,0),mp.clear();
	for(int i = 0;i<n;++i) id[i]=i;
	int l=0,r=n-1,mid;
	while(l<r){
		mid=l+r>>1;
		if(qey(l,mid)>0) r=mid;
		else l=mid+1;
	}
	le[0]=ri[0]=nl=nr=l;
	for(int i = 1;i<n;++i) solve(i);
	sort(id,id+n,cmp);
	for(int j = 0,i=id[j],t;j<n;i=id[++j])
		t=sgt.qy(le[i]),
		ans[t]=i,sgt.cg(t);
	return ans;
}
