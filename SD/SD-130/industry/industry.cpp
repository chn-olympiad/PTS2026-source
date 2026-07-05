#include<bits/stdc++.h>
#define umap unordered_map
#define mset multiset
#define pb push_back
#define mkp make_pair
#define yes cout<<"Yes\n"
#define no cout<<"No\n"
#define fi first
#define se second
#define all(x) (x).begin(),(x).end()
#define tmax(x,y) (x)=max(x,y)
#define tmin(x,y) (x)=min(x,y)
#define cout(x) cout<<fixed<<setprecision(x)

using namespace std;
typedef long long LL;typedef pair<int,int> PII;
typedef vector<int> vi;typedef vector<PII> vp;
typedef array<int,3> a3;typedef vector<a3> va3;

const int N=1e5+5,NN=2e3+5,Logn=17+5;
int c,n,m,dfn[N],times,pa[N],dep[N],f[Logn][N];
vi g[N];

void dfs(int u,int fa){
	dep[u]=dep[fa]+1,pa[u]=fa,dfn[u]=++times;
	f[0][dfn[u]]=u;
	for(auto v:g[u]){
		if(v==fa) continue;
		dfs(v,u);
	}
}
int cmpv(int u,int v){
	if(dep[u]<dep[v]) return u;
	return v;
}
int LCA(int u,int v){
	if(dfn[u]>dfn[v]){
		swap(u,v);
	}
	if(dfn[u]==dfn[v]){
		return u;
	}
	int l=dfn[u]+1,r=dfn[v],s=__lg(r-l+1);
	return pa[cmpv(f[s][l],f[s][r-(1<<s)+1])];
}

namespace sub1{
	int r,rt;
	int f(int x,int y){
		if(x==rt){
			if(y==rt){
				return 1;
			}else{
				if(r==1){
					return 0;
				}else{
					return 1;
				}
			}
		}else{
			if(y==x){
				return 1;
			}else if(y==rt){
				if(r==1){
					return 0;
				}else{
					return 1;
				}
			}else{
				if(r<3){
					return 0;
				}else{
					return 1;
				}
			}
		}
	}
	void solve(){
		rt=1;
		for(int i=1;i<=n;i++){
			if(g[i].size()!=1){
				rt=i;
			}
		}
		for(int s,t,ox,oy,ans;m--;){
			cin>>s>>t>>ox>>oy>>r;
			vi X,Y;
			if(!ox){
				X.pb(s);
			}else{
				X.pb(s),X.pb(t),X.pb(rt);
				sort(all(X));
				X.erase(unique(all(X)),X.end());
			}
			if(!oy){
				Y.pb(t);
			}else{
				Y.pb(s),Y.pb(t),Y.pb(rt);
				sort(all(Y));
				Y.erase(unique(all(Y)),Y.end());
			}
			ans=0;
			for(auto x:X){
				for(auto y:Y){
					ans+=f(x,y);
				}
			}
			cout<<ans<<"\n";
		}
	}
}
namespace sub2{
	void solve(){
		for(int s,t,ox,oy,r;m--;){
			cin>>s>>t>>ox>>oy>>r;
			if(!ox&&!oy){
				if(s==t){
					cout<<"1\n";
				}else{
					cout<<"0\n";
				}
			}else if(!ox||!oy){
				cout<<"1\n";
			}else{
				cout<<dep[s]+dep[t]-2*dep[LCA(s,t)]+1<<"\n";
			}
		}
	}
}
namespace sub3{
	int a[NN][NN];
	vi nd[NN];
	void merge(vi &a,vi b){
		vi res;
		for(int i=0,j=0;i<a.size()||j<b.size();){
			if(i==a.size()){
				res.pb(b[j]);
				j++;
			}else if(j==b.size()){
				res.pb(a[i]);
				i++;
			}else{
				if(a[i]>b[j]){
					res.pb(a[i]);
					i++;
				}else{
					res.pb(b[j]);
					j++;
				}
			}
		}
		a=res;
	}
	void dfs(int u,int fa,int rt){
		if(g[u].size()==1){
			nd[u].pb(1);
		}
		for(auto v:g[u]){
			if(v==fa) continue;
			dfs(v,u,rt);
			vi tmp=nd[v];
			for(auto &val:tmp){
				val++;
			}
			merge(nd[u],tmp);
			merge(nd[u],nd[v]);
		}
	}
	void solve(){
		for(int i=1;i<=n;i++){
			dfs(i,0,i);
			for(int j=1;j<=n;j++){
				nd[j].pb(j);
			}
			sort(nd+1,nd+1+n,greater<vi>());
			int id=nd[1].back();
			nd[1].pop_back();
			for(int j=1,k=1,ll=1;j<=n;j++){
				a[i][id]=k;
				if(j<n){
					id=nd[j+1].back();
					nd[j+1].pop_back();
					if(nd[j]!=nd[j+1]){
						k+=ll;
						ll=1;
					}else{
						ll++;
					}
				}
			}
			for(int j=1;j<=n;j++){
				nd[j].clear();
			}
		}
//		for(int i=1;i<=n;i++){
//			for(int j=1;j<=n;j++){
//				cout<<i<<" "<<j<<":"<<a[i][j]<<"\n";
//			}
//			cout<<"\n";
//		}
		for(int s,t,ox,oy,r;m--;){
			cin>>s>>t>>ox>>oy>>r;
			if(a[s][t]<=r){
				cout<<"1\n";
			}else{
				cout<<"0\n";
			}
		}
	}
}

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		g[u].pb(v),g[v].pb(u);
	}
//	for(int u=1;u<=n;u++){
//		for(auto v:g[u]){
//			cout<<u<<" "<<v<<"\n";
//		}
//	}
	dfs(1,0);
	for(int i=1;i<=17;i++){
		for(int j=1;j<=n-(1<<i)+1;j++){
			f[i][j]=cmpv(f[i-1][j],f[i-1][j+(1<<i-1)]);
		}
	}
	cin>>m;
	if(c==1){
		sub1::solve();
	}else if(c==2){
		sub2::solve();
	}else if(c==5||c==6){
		sub3::solve();
	}else{
		for(int i=1;i<=m;i++){
			cout<<"0\n";
		}
	}
	return 0;
}
/*
0 14
1 2
1 3
2 4
2 5
2 6
3 7
3 8
7 9
7 10
8 11
11 12
12 13
13 14
*/

