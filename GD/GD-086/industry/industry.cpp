#include<bits/stdc++.h>
using namespace std;
const int N=1e5+1;
int n,fa[N][19],d[N],m;
vector<int>E[N];
int lca(int x,int y){
	if(d[x]<d[y])
		swap(x,y);
	for(int i=18;i>=0;i--)
		if(d[fa[x][i]]>=d[y])
			x=fa[x][i];
	if(x==y)
		return x;
	for(int i=18;i>=0;i--)
		if(fa[x][i]!=fa[y][i])
			x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
void dfs(int u,int pa){
	d[u]=d[pa]+1;
	fa[u][0]=pa;
	for(int i=1;i<19;i++)
		fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int v:E[u]){
		if(v==pa)
			continue;
		dfs(v,u);
	}
}
namespace solve1{
	int vis[N];
	void solve(){
		int rt;
		for(int i=1;i<=n;i++)
			if(vis[i]>1)
				rt=i;
		cin>>m;
		while(m--){
			int x,y,op1,op2,r;
			cin>>x>>y>>op1>>op2>>r;
			if(x==y)cout<<1<<"\n";
			else if(x==rt||y==rt){
				if(!op1)cout<<(op2==1?1+(r>=2):(r>=2))<<"\n";
				else cout<<(op2==1?1+(r>=2)+1+(r>=2):(r>=2)+1)<<"\n";
			}
			else{
				if(!op1&&!op2) cout<<(r>=3)<<"\n";
				else if(op1&&op2) cout<<3+4*(r>=2)+2*(r>=3)<<"\n";
				else cout<<1+(r>=2)+(r>=3)<<"\n";
			}
		}
	}
}
namespace solve2{
	void solve(){
		cin>>m;
		while(m--){
			int x,y,op1,op2,r;
			cin>>x>>y>>op1>>op2>>r;
			if(x==y)cout<<1<<"\n";
			else if(op1+op2<=1) cout<<op1+op2<<"\n";
			else cout<<d[x]+d[y]-2*d[lca(x,y)]+1<<"\n";
		}
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(NULL);
	int id;
	cin>>id;
	cin>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		E[x].push_back(y);
		E[y].push_back(x);
		solve1::vis[x]++;
		solve1::vis[y]++;
	}
	dfs(1,0);
	if(id==1)
		solve1::solve();
	if(id==2)
		solve2::solve();
	return 0;
} 
