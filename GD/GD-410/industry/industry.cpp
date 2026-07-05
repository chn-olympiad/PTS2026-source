#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m;
int idx,dep[N],fa[N],dfn[N];
struct node{
	int u,d;
	bool operator<(const node&rhs)const{return d<rhs.d;}
}st[17][N];
vector<int>G[N];
inline int lca(int u,int v){
	if(u==v)return u;
	if((u=dfn[u])>(v=dfn[v]))swap(u,v);
	int s=__lg(v-u);
	return fa[min(st[s][u+1],st[s][v-(1<<s)+1]).u];
}void dfs(int u){
	dep[u]=dep[fa[u]]+1;
	st[0][dfn[u]=++idx]={u,dep[u]};
	for(int v:G[u]){
		if(v!=fa[u]){
			fa[v]=u;
			dfs(v);
		}
	}
}
namespace test1{
	void work(){
		int x=0;
		for(int i=1;i<=n;++i)if(G[i].size()==n-1)x=i;
		auto f=[&x](int u,int v){
			if(u==x){
				if(v==x)return 1;
				return 2;
			}if(v==u)return 1;
			if(v==x)return 2;
			return 3;
		};
		auto path=[&x](int u,int v)->vector<int>{
			if(v==x)swap(u,v);
			if(u==x){
				if(v==x)return{u};
				return{u,v};
			}return{u,x,v};
		};
		for(int s,t,ox,oy,r;m--;){
			cin>>s>>t>>ox>>oy>>r;
			int ans=0;
			vector<int>X,Y;
			if(ox)X=path(s,t);
			else X={s};
			if(oy)Y=path(s,t);
			else Y={t};
			for(int x:X){
				for(int y:Y){
					if(f(x,y)<=r){
						++ans;
					}
				}
			}cout<<ans<<'\n';
		}
	}
}
namespace test2{
	void work(){
		for(int s,t,ox,oy,r;m--;){
			cin>>s>>t>>ox>>oy>>r;
			if(ox&&oy)cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
			else if(ox||oy||s==t)cout<<"1\n";
			else cout<<"0\n";
		}
	}
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0);
	freopen("industry.in","r",stdin);freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,u,v;i<n;++i){
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}cin>>m;
	if(c==1){
		test1::work();
		return 0;
	}dfs(1);
	for(int i=1;i<17;++i){
		for(int j=1;j+(1<<i)-1<=n;++j){
			st[i][j]=min(st[i-1][j],st[i-1][j+(1<<i-1)]);
		}
	}if(c==2){
		test2::work();
		return 0;
	}
}