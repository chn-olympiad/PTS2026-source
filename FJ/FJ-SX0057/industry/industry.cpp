#include<bits/stdc++.h>
using namespace std;
int read(){
    int x=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        x=x*10+ch-'0';
        ch=getchar();
    }
    return x*f;
}
const int N=1e5+10;
int c,n,m;
vector<int> e[N];
namespace Spirit{
	int fa[N],dep[N];
	void dfs(int u,int lt){
		fa[u]=lt;
		dep[u]=dep[lt]+1;
		for (int v:e[u]){
			if(v==lt) continue;
			dfs(v,u);
		}
	}
	void solve(){
		int rt=0;
		for (int i=1;i<=n;i++){
			if((int)e[i].size()==n-1){
				rt=i;
				break;
			}
		}
		dfs(1,0);
		m=read();
		while(m--){
			int s,t,ox,oy,r;
			s=read();
			t=read();
			ox=read();
			oy=read();
			r=read();
			int ans=0;
			vector<int> x,y;
			if(ox==0) x.push_back(s);
			else {
				int u,v;
				u=s,v=t;
				while(u!=v){
					if(dep[u]<dep[v]) swap(u,v);
					x.push_back(u);
					u=fa[u];
				}
				x.push_back(u);
			}
			if(oy==0) y.push_back(t);
			else {
				int u,v;
				u=s,v=t;
				while(u!=v){
					if(dep[u]<dep[v]) swap(u,v);
					y.push_back(u);
					u=fa[u];
				}
				y.push_back(u);
			}
			for (int u:x){
				for (int v:y){
					int f=0;
					if(u==v) f=1;
					else if(u==rt) f=2;
					else if(v==rt) f=2;
					else f=3;
					if(f<=r) ans++;
				}
			}
			printf("%d\n",ans);
		}
	}
}
namespace Faze{
	int fa[N],dep[N],son[N],sz[N],dfn[N],top[N],cnt;
	struct Segmentree{
		int lazy,sum;
	}t[4*N];
	void dfs(int u,int lt){
		sz[u]=1;
		fa[u]=lt;
		dep[u]=dep[lt]+1;
		for (int v:e[u]){
			if(v==lt) continue;
			dfs(v,u);
			sz[u]+=sz[v];
			if(sz[son[u]]<sz[v]) son[u]=v;
		}
	}
	void dfs1(int u,int lt,int tp){
		top[u]=tp;
		dfn[u]=++cnt;
		if(son[u]) dfs1(son[u],u,tp);
		for (int v:e[u]){
			if(v==lt||v==son[u]) continue;
			dfs1(v,u,v);
		}
	}
	void pushdown(int q,int l,int r){
		if(t[q].lazy==0) return ;
		int mid=(l+r)/2;
		t[q*2].lazy+=t[q].lazy;
		t[q*2+1].lazy+=t[q].lazy;
		t[q*2].sum+=t[q].lazy*(mid-l+1);
		t[q*2+1].sum+=t[q].lazy*(r-mid);
		t[q].lazy=0;
	}
	void add(int q,int l,int r,int L,int R,int d){
		if(L<=l&&r<=R){
			t[q].lazy+=d;
			t[q].sum+=d*(r-l+1);
			return ;
		}
		pushdown(q,l,r);
		int mid=(l+r)/2;
		if(L<=mid) add(q*2,l,mid,L,R,d);
		if(R>mid) add(q*2+1,mid+1,r,L,R,d);
		t[q].sum=t[q*2].sum+t[q*2+1].sum;
	}
	int query(int q,int l,int r,int L,int R){
		if(L<=l&&r<=R) return t[q].sum;
		pushdown(q,l,r);
		int mid=(l+r)/2;
		int sum=0;
		if(L<=mid) sum+=query(q*2,l,mid,L,R);
		if(R>mid) sum+=query(q*2+1,mid+1,r,L,R);
		return sum;
	}
	void add_LCA(int u,int v,int d){
		while(top[u]!=top[v]){
			if(dep[top[u]]<dep[top[v]]) swap(u,v);
			add(1,1,n,dfn[top[u]],dfn[u],d);
			u=fa[top[u]];
		}
		if(dep[u]<dep[v]) swap(u,v);
		add(1,1,n,dfn[v],dfn[u],d);
	}
	int query_LCA(int u,int v){
		int sum=0;
		while(top[u]!=top[v]){
			if(dep[top[u]]<dep[top[v]]) swap(u,v);
			sum+=query(1,1,n,dfn[top[u]],dfn[u]);
			u=fa[top[u]];
		}
		if(dep[u]<dep[v]) swap(u,v);
		sum+=query(1,1,n,dfn[v],dfn[u]);
		return sum;
	}
	void solve(){
		dfs(1,0);
		dfs1(1,0,1);
		m=read();
		while(m--){
			int s,t,ox,oy,r;
			s=read();
			t=read();
			ox=read();
			oy=read();
			r=read();
			int ans=0;
			if(ox==0) add_LCA(s,s,1);
			else add_LCA(s,t,1);
			if(oy==0) ans+=query_LCA(t,t);
			else ans+=query_LCA(s,t);
			if(ox==0) add_LCA(s,s,-1);
			else add_LCA(s,t,-1);
			printf("%d\n",ans);
		}
	}
}
namespace Navi{
	int fa[N],sz[N];
	void dfs(int u,int lt){
		fa[u]=lt;
		sz[u]=1;
		for (int v:e[u]){
			if(v==lt) continue;
			dfs(v,u);
			sz[u]+=sz[v];
		}
	}
	void solve(){
		dfs(1,0);
		m=read();
		while(m--){
			int s,t,ox,oy,r;
			s=read();
			t=read();
			ox=read();
			oy=read();
			r=read();
			int ans=0,maxn=-1,maxsz=-1;
			for (int v:e[s]){
				int tmp=0;
				if(v==fa[s]) tmp=n-sz[s];
				else tmp=sz[v];
				if(tmp>=maxsz) maxsz=tmp,maxn=v;
			}
			if(s==t||maxn==t) ans=1;
			printf("%d\n",ans);
		}
	}
}
namespace Falcons{
	int sz[N];
	void dfs(int u,int lt){
		sz[u]=1;
		for (int v:e[u]){
			if(v==lt) continue;
			dfs(v,u);
			sz[u]+=sz[v];
		}
	}
//	bool cmp(pair<int,int> x,pair<int,int> y){
	//	return x.first>y.first;
	//}
	void solve(){
		m=read();
		while(m--){
			int s,t,ox,oy,r;
			s=read();
			t=read();
			ox=read();
			oy=read();
			r=read();
			int ans=0;
			dfs(s,0);
			vector<pair<int,int> > ss;
			for (int i=1;i<=n;i++) ss.push_back(make_pair(-sz[i],i));
			sort(ss.begin(),ss.end());
			for (int i=1;i<=n;i++){
				if(ss[i-1].second==t){
					int sum=1;
					for (int j=1;j<i;j++) if(ss[j-1].first!=ss[i-1].first) sum++;
					if(sum<=r) ans=1;
					break;
				}
			}
			printf("%d\n",ans);
		}
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();
	n=read();
	for (int i=1;i<n;i++){
		int u,v;
		u=read();
		v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if(c==1) Spirit::solve();
	else if(c==2) Faze::solve();
	else if(c==3||c==4) Navi::solve();
	else if(c>=5&&c<=8) Falcons::solve();
}
//两天能否上 200 pts?
//一年又结束了
//唐了，没看到树是随机的，无所谓，打个树剖保证正确性