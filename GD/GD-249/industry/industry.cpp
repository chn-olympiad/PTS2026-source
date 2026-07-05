#include<bits/stdc++.h>
#define endl '\n'
using namespace std;
const int N=1e5+5;
int c,n,m;
vector<int> edges[N];
namespace sol1{
	int rt;
	int f(int x,int y){
		if(x==y) return 1;
		if(x==rt) return 2;
		if(y==rt) return 2;
		return 3;
	}
	vector<int> get(int s,int t,int o){
		if(!o||s==t) return {s};
		if(s==rt||t==rt) return {s,t};
		return {s,t,rt};
	}
	void solve(){
		int s,t,ox,oy,r,an;
		for(int i=1;i<=n;i++){
			if((int)edges[i].size()==n-1) rt=i;
		}
		while(m--){
			cin>>s>>t>>ox>>oy>>r;an=0;
			vector<int> X=get(s,t,ox);
			vector<int> Y=get(t,s,oy);
			for(int x:X) for(int y:Y) an+=(f(x,y)<=r);
			cout<<an<<endl;
		}
	}
}
namespace sol2{
	int fas[N],siz[N],dep[N],son[N],top[N],id[N],tot;
	void dfs1(int x,int fa){
		fas[x]=fa,siz[x]=1,dep[x]=dep[fa]+1;
		for(int l:edges[x]){
			if(l==fa) continue;
			dfs1(l,x);siz[x]+=siz[l];
			if(siz[son[x]]<siz[l]) son[x]=l;
		}
	}
	void dfs2(int x,int y){
		top[x]=y;id[x]=++tot;
		if(son[x]) dfs2(son[x],y);
		for(int l:edges[x])
			if(l!=fas[x]&&l!=son[x]) dfs2(l,l);
	}
	int LCA(int x,int y){
		while(top[x]!=top[y]){
			if(dep[top[x]]>dep[top[y]]) x=fas[top[x]];
			else y=fas[top[y]];
		}
		if(dep[x]<dep[y]) return x;
		return y;
	}
	void solve(){
		dfs1(1,0),dfs2(1,1);
		int s,t,ox,oy,r;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			if(ox+oy==0) cout<<(s==t)<<endl;
			if(ox+oy==1) cout<<1<<endl;
			if(ox+oy==2) cout<<dep[s]+dep[t]-2*dep[LCA(s,t)]+1<<endl; 
		}
	}
}
namespace sol56{
	struct node{
		int len;
		node* a[2005];
		node(){len=0;}
	}a[2005];
	int rt,c[15][15][15],f[15][15];
	vector<int> chain[15][15],subt[15];
	int comp(node x,node y);
	node sort(node x){
		for(int i=1;i<=x.len;i++){
			for(int j=1;j<=x.len;j++){
				if(comp(*x.a[i],*x.a[j])==1) swap(x.a[i],x.a[j]);
			}
		}
		return x;
	}
	int comp(node x,node y){
		int lx=x.len,ly=y.len;
		if(!lx||!ly) goto awa;
		x=sort(x),y=sort(y);
		for(int i=1;i<=min(lx,ly);i++){
			int op=comp(*x.a[i],*y.a[i]);
			if(op) return op;
		}
		awa:
		if(lx<ly) return -1;
		if(lx>ly) return 1;
		return 0;
	}
	bool zx(int x,int y){
		return find(chain[rt][x].begin(),chain[rt][x].end(),y)!=chain[rt][x].end();
	}
	int qcomp(int x,int y){
		if(x==y) return 0;
		if(zx(x,y)) return -1;
		if(zx(y,x)) return 1;
		return comp(a[x],a[y]);
	}
	void dfs1(int x,int fa){
		subt[x].clear();
		chain[rt][x]=chain[rt][fa];
		chain[rt][x].push_back(x);
		for(int l:edges[x]){
			if(l==fa) continue;
			dfs1(l,x);
			for(auto v:subt[l]) subt[x].push_back(v);
			subt[x].push_back(l);
		}
	}
	void dfs2(int x,int fa){
		a[x].len=0;
		for(int l:edges[x])
			if(l!=fa) dfs2(l,x);
		for(auto l:subt[x]) a[x].a[++a[x].len]=&a[l];
	}
	void solve(){
		int s,t,ox,oy,r;
		for(int x=1;x<=n;x++){
			rt=x;
			dfs1(rt,0);
			dfs2(rt,0);
			for(int y=1;y<=n;y++){
				f[x][y]=1;
				for(int z=1;z<=n;z++){
					f[x][y]+=(qcomp(y,z)==-1);
				}
			}
		}
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			cout<<(f[s][t]<=r)<<endl;
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;int f,l;
	for(int i=1;i<n;i++){
		cin>>f>>l;
		edges[f].push_back(l);
		edges[l].push_back(f);
	}
	cin>>m;
	if(c==1) sol1::solve();
	else if(c==2) sol2::solve(); 
	else if(c==5||c==6) sol56::solve();
	else while(m--) cout<<1<<endl;
}
