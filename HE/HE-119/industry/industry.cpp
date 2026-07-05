#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=2e3+100;
int c,n,m,ans;
struct node{
	int id,x,ff,pa;
}f[N][N];
vector<int> G[N];
void dfs(int u,int v,int fa){
	f[v][u].ff=fa;
	int in=0;
	for(auto i:G[u]){
		if(i!=fa){
			in++;dfs(i,v,u);
			f[v][u].x+=f[v][i].x;
		}
	}
	if(in==0){
		f[v][u].x=1;
	}
	else f[v][u].x+=1;
	return ;
}
void dfs2(int v,int u,int r){
	for(auto i:G[u]){//id
		if(i!=f[v][f[v][u].id].ff){
//			cout<<u<<" "<<v<<" "<<i<<" "<<f[v][f[v][i].id].pa<<" "<<f[v][f[v][i].id].ff<<" "<<f[v][i].id<<'\n';
			if(f[v][f[v][i].id].pa<=r)ans++;
			dfs(v,i,r);
		}
	}
}
bool cmp(node x,node y){
	return x.x>y.x;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		G[u].push_back(v);G[v].push_back(u);
	}
	for(int i=1;i<=n;i++){
		dfs(i,i,i);
		for(int j=1;j<=n;j++){
			f[i][j].id=j;
		}
		sort(f[i]+1,f[i]+1+n,cmp);
		int k=1,be=f[i][1].x;
		for(int j=1;j<=n;j++){
			if(f[i][j].x!=be)k++,be=f[i][j].x;
			f[i][j].pa=k;
		}
	}
//	cout<<"\n\n\n";
//	for(int i=1;i<=n;i++){
//		for(int j=1;j<=n;j++){
//			cout<<f[i][j].id<<" "<<f[i][j].x<<" "<<f[i][j].ff<<" "<<f[i][j].pa<<'\n';
//		}
//		cout<<'\n';
//	}
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r,xx,yy;cin>>s>>t>>ox>>oy>>r;ans=0;
//		cout<<1<<'\n';
		if(ox==0)xx=s;
		if(oy==0)yy=t;
//		dfs2(xx,yy,r);
//		for(int i=1;i<=n;i++){
//			
//		}
		if(f[xx][f[xx][yy].id].pa<=r)ans++;
		cout<<ans<<'\n';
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
/*
0
6
4 2
6 3
3 4
5 1
1 3
23
3 3 0 1 4
2 1 1 1 4
1 5 0 0 6
1 1 1 0 3
3 3 1 1 2
3 3 1 0 6
2 1 0 0 5
6 3 1 0 3
5 6 1 1 1
3 5 0 0 4
6 6 0 0 4
1 1 1 0 1
3 2 1 0 1
5 5 1 1 4
2 4 0 1 5
6 2 0 0 4
6 4 0 0 5
5 1 1 1 3
6 1 1 1 1
6 3 1 0 2
5 6 1 0 6
3 1 0 0 4
1 2 0 1 6
0
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
10
9 6 0 0 8
7 2 0 0 10
4 3 0 0 10
9 10 0 0 1
8 10 0 0 3
10 1 0 0 10
8 6 0 0 3
7 5 0 0 6
10 9 0 0 10
4 9 0 0 2

*/

