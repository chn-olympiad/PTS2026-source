#include<bits/stdc++.h>
using namespace std;
#define rep(i,l,r) for(int i=l;i<=r;++i)
const int N=1e5+10,M=4010;
struct Q{
	int s,t,ox,oy,r;
} q[N];
int n,m,c,d[N],pos=-1;
vector<int> e[N];
inline int chk(int x,int y,int r){
	int rk=0;
	if(x==pos){
		if(y==pos) rk=1;
		else rk=2;
	}
	else{
		if(x==y) rk=1;
		else if(y==pos) rk=2;
		else rk=3;
	}
	if(rk<=r) return 1;
	return 0; 
}
int fa[N][20],dep[N],sz[N];
void dfs(int u,int p){
	sz[u]=1;
	dep[u]=dep[p]+1,fa[u][0]=p;
	rep(i,1,19) fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int v:e[u]){
		if(v==p) continue;
		dfs(v,u);
		sz[u]+=sz[v];
	}
}
inline int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=19;i>=0;--i) if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
	if(x==y) return x;
	for(int i=19;i>=0;--i) if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
vector<int> a[M];
bool chk(vector<int> &x,vector<int> &y){//´óÓÚ 
	int s1=(int)x.size()-2,s2=(int)y.size()-2;
	for(int i=max(s1,s2);i>=0;--i){
		int a,b;
		if(i>s1) a=0;
		else a=x[i];
		if(i>s2) b=0;
		else b=y[i];  
		if(a==b) continue;
		if(a>b) return 2;
		else if(a<b) return 0;
	}
	return 1;
}
bool cmp(vector<int> &x,vector<int> &y){
	if(chk(x,y)>=1) return 1;
	return 0;
}
void dfs2(int u,int fa){
	if((int)e[u].size()==1&&fa!=0){
		a[u][0]=1;
		return ;
	}
	for(int v:e[u]){
		if(v==fa) continue;
		dfs2(v,u);
		rep(j,0,sz[v]) a[u][j+1]+=a[v][j];
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin>>c;
	cin>>n;
	rep(i,1,n-1){
		int x,y;
		cin>>x>>y;
		++d[x],++d[y]; 
		e[x].push_back(y),e[y].push_back(x);
	}
	cin>>m;
	bool f=1;
	rep(i,1,m){
		cin>>q[i].s>>q[i].t>>q[i].ox>>q[i].oy>>q[i].r;
		if(q[i].r!=1) f=0;
	}
	rep(i,1,n) if(d[i]==n-1) pos=i; 
	if(pos!=-1){
		rep(i,1,m){
//			if(i==16){
//				cout<<q[i].s<<" "<<q[i].t<<" "<<q[i].ox<<" "<<q[i].oy<<" "<<q[i].r<<"\n";
//			}
			vector<int> a,b;
			a.clear(),b.clear();
			if(q[i].ox==0) a.push_back(q[i].s);
			else{
				a.push_back(q[i].s);
				if(q[i].s!=q[i].t)a.push_back(q[i].t);
				if(q[i].s!=pos&&q[i].t!=pos) a.push_back(pos);
			}
			if(q[i].oy==0) b.push_back(q[i].t);
			else{
				b.push_back(q[i].t);
				if(q[i].s!=q[i].t) b.push_back(q[i].s);
				if(q[i].s!=pos&&q[i].t!=pos) b.push_back(pos);
			}
			int res=0;
			for(int x:a) for(int y:b) res+=chk(x,y,q[i].r);
			cout<<res<<"\n";
		}
		return 0;
	}
	dfs(1,0);
	if(f){
		rep(i,1,m){
//			if(i==1){
//				cout<<q[i].s<<" "<<q[i].t<<" "<<q[i].ox<<" "<<q[i].oy<<" "<<q[i].r<<"\n";
//			}
			if(q[i].ox==0&&q[i].oy==0){
				if(q[i].s==q[i].t) cout<<1<<"\n";
				else cout<<0<<"\n";
			}
			else if(q[i].ox==0&&q[i].oy==1){
				cout<<1<<"\n";
			}
			else if(q[i].ox==1&&q[i].oy==0){
				cout<<1<<"\n";
			}
			else{
				int lc=lca(q[i].s,q[i].t);
				cout<<dep[q[i].s]+dep[q[i].t]-2*dep[lc]+1<<"\n";
			}
		}
		return 0;
	}
	
	rep(i,1,m){
		if(q[i].ox==0&&q[i].oy==0){
			rep(i,1,n) a[i].clear();
			rep(i,1,n){
				rep(j,1,sz[i]+2) a[i].push_back(0);
				a[i].push_back(i);
			}
			dfs2(q[i].s,0);
			sort(a+1,a+n+1,cmp);
//			continue;
//			rep(i,1,n){
//				rep(j,0,n) cout<<a[i][j]<<" ";
//				if(i>=2) cout<<chk(a[i],a[i-1])<<" ";
//				cout<<"\n";
//			}
			int rk=1,res=1e9;
			if(a[1].back()==q[i].t) res=1;
			rep(i,2,n){
				if(chk(a[i],a[i-1])!=1){
					++rk;
				}
				if(a[i].back()==q[i].t) res=rk;
			}
			if(res<=q[i].r) cout<<1<<"\n";
			else cout<<0<<'\n';
		}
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
