#include<bits/stdc++.h>
#include "perm.h"
#define eb emplace_back
#define Mp make_pair
#define il inline
#define fi first
#define se second
#define gc getchar
#define pc putchar
#define mems(x,y) memset(x,y,sizeof x)
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define drep(i,x,y) for(int i=(x);i>=(y);i--)
#define go(i,u) for(int i=head[u];i;i=e[i].nxt)
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N=3e4+7,M=-1,inf=0x3f3f3f3f,mod=0;
const ll INF=1ll*inf*inf;
int n,m,a[N],f[N],g[N];
bool vis[N];
struct node{
	int l,r,v;
	bool operator<(const node &rhs)const{
		return l!=rhs.l?l>rhs.l:r<rhs.r;
	}
};
struct DSU{
	int fa[N];
	void init(){
		rep(i,0,n){
			fa[i]=i;
		}
	}
	int fd(int x){
		return fa[x]==x?x:fa[x]=fd(fa[x]); 
	}
	il void mrg(int x,int y){
		x=fd(x),y=fd(y);
		fa[x]=y;
	}
}D;
std::vector<int> perm(int n){
	::n=n,D.init();
	int p=0;
	mems(a,-1),mems(vis,0);
	rep(i,0,n-1){
		f[i]=query(0,i);
		if(f[i]!=p){
			a[i]=p,p=f[i];
			vis[a[i]]=1;
			D.mrg(i,i+1);
		}
	}
	p=0;
	drep(i,n-1,0){
		g[n-i-1]=query(i,n-1);
		if(g[n-i-1]!=p){
			a[i]=p,p=g[n-i-1];
			vis[a[i]]=1;
			D.mrg(i,i+1);
		}
	}
	vector<node> vec;
	rep(i,0,n-1){
		if(vis[i]){
			continue;
		}
		int l=upper_bound(g,g+n,i)-g-1,r=upper_bound(f,f+n,i)-f-1;
		l=n-l-1;
		vec.eb((node){l,r,i});
	}
	sort(vec.begin(),vec.end());
	for(auto [l,r,v]:vec){
		int p=D.fd(l);
		a[p]=v,D.mrg(p,p+1);
	}
	vector<int> ans;
	rep(i,0,n-1){
		ans.eb(a[i]);
	}
	return ans;
}
void init(int c,int t){
}
