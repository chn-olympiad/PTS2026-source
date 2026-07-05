#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+5;
int c,a[N],dfn[N],dep[N],lg[N],st[N][25],cnt;
vector<int> tree[N];
void dfs(int u,int fa){
	dfn[u]=++cnt;
	st[cnt][0]=fa;
	dep[u]=dep[fa]+1;
	for(auto it:tree[u]){
		if(it==fa)
			continue;
		dfs(it,u);
	}
}
int mymin(int x,int y){
	if(dfn[x]<dfn[y])
		return x;
	return y;
}
int lca(int u,int v){
	if(u==v)
		return u;
	u=dfn[u],v=dfn[v];
	if(u>v)
		swap(u,v);
	int d=lg[v-u];
	return mymin(st[u+1][d],st[v-(1<<d)+1][d]);
}
int dis(int x,int y){
	int LCA=lca(x,y);
	return dep[x]+dep[y]-2*dep[LCA]+1;
}
void solve(){
	if(c==1){
		int n;
		cin>>n;
		int root=0;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			a[u]++;
			a[v]++;
		}
		for(int i=1;i<=n;i++)
			if(a[i]>1)
				root=i;
		int m;
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)
				cout<<1<<"\n";
			else if(s!=root&&t!=root){
				if(ox==0&&oy==0){
					if(r<3)
						cout<<0<<"\n";
					else
						cout<<1<<"\n";
				}
				else if(ox+oy==1){
					if(r<1)
						cout<<0<<"\n";
					else if(r<2)
						cout<<1<<"\n";
					else if(r<3)
						cout<<2<<"\n";
					else
						cout<<3<<"\n";
				}
				else{
					if(r<1)
						cout<<0<<"\n";
					else if(r<2)
						cout<<3<<"\n";
					else if(r<3)
						cout<<7<<"\n";
					else
						cout<<9<<"\n";					
				}
			}
			else{
				if(ox==0&&oy==0){
					if(r<2)
						cout<<0<<"\n";
					else
						cout<<1<<"\n";
				}
				else if(ox+oy==1){
					if(r<1)
						cout<<0<<"\n";
					else if(r<2)
						cout<<1<<"\n";
					else
						cout<<2<<"\n";
				}
				else{
					if(r<1)
						cout<<0<<"\n";
					else if(r<2)
						cout<<2<<"\n";
					else
						cout<<4<<"\n";
				}
			}
		}
	}
	else if(c==2){
		int n;
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			tree[u].push_back(v);
			tree[v].push_back(u);
		}
		dfs(1,0);
		lg[0]=-1;
		for(int i=1;i<=n;i++)
			lg[i]=lg[i/2]+1;
		for(int j=1;j<=lg[n];j++)
			for(int i=1;i+(1<<j)-1<=n;i++)
				st[i][j]=mymin(st[i][j-1],st[i+(1<<(j-1))][j-1]);
		int m;
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==1&&oy==1)
				cout<<dis(s,t)<<"\n";
			else if(ox==0&&oy==0&&s!=t)
				cout<<0<<"\n";
			else
				cout<<1<<"\n";
		}
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int t=1;
	cin>>c;
	while(t--)
		solve();
	return 0;
}
