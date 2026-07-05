#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5,M=2e3+5;
int s,t,o1,o2,r,n,m,C,x,y;
struct node{
	vector<int>t;	
}c[N];
int f[M][M],prt[M];
int h[M][M];
vector<int>g[N];
int cmp(int a,int b){
	if(f[a][b]!=826) return f[a][b];
	if(c[a].t.size()==0&&c[b].t.size()==0)
		return 0;
	if(c[a].t.size()==0)
		return -1;
	if(c[b].t.size()==0) 
		return 1;
	for(int i=0;i<min(c[a].t.size(),c[b].t.size());i++){
		int x=cmp(c[a].t[i],c[b].t[i]);
		if(x!=0) return f[a][b]=x;
	}
	if(c[a].t.size()>c[b].t.size()) return f[a][b]=1;
	if(c[a].t.size()<c[b].t.size()) return f[a][b]=-1;
	return f[a][b]=0;
}
bool ccp(int x,int y){
	return cmp(x,y)==1;
}
void dfs(int u,int fa){
	prt[u]=fa;
	for(auto x:g[u]){
		if(x==fa) continue;
		dfs(x,u);
	}
	while(fa!=0){
		c[fa].t.push_back(u);
		fa=prt[fa];
	}
	sort(c[u].t.begin(),c[u].t.end(),ccp);
}
void work(int x){
	for(int i=1;i<=n;i++){
		c[i].t.clear();
		for(int j=1;j<=n;j++)
			f[i][j]=826;
	}
	dfs(x,0);
	int rak=1,num=-1;
	for(int i=0;i<c[x].t.size();i++){
		num++;
		if(i!=0&&cmp(c[x].t[i],c[x].t[i-1])!=0){
			rak+=num;
			num=0;
		}
		h[x][c[x].t[i]]=rak+1;
	}
	h[x][x]=1;
}
namespace P1{
	int root;
	int W1(int x,int y){
		if(x==root)
			return (y!=root)+1<=r;
		if(y==x)
			return 1<=r;
		return (y!=root)+2<=r;
	}
	int W2(int x){
		int ans=0;
		ans+=W1(x,s);
		if(s!=t) ans+=W1(x,t);
		if(s!=root&&t!=root) ans+=W1(x,root);
		return ans;	
	}
	void solve1(){
		cin>>m;
		for(int i=1;i<=n;i++) 
			if(g[i].size()==n-1)
				root=i;	
		while(m--){
			cin>>s>>t>>o1>>o2>>r;
			if(o1==1&&o2==1){
				int ans=0;
				ans+=W2(s);
				if(s!=t) ans+=W2(t);
				if(s!=root&&t!=root){ans+=W2(root);} 
				cout<<ans<<'\n';
			}
			else if(o1==1&&o2==0){
				int ans=0;
				ans+=W1(s,t);
				if(s!=t) ans+=W1(t,t);
				if(s!=root&&t!=root) ans+=W1(root,t);
				cout<<ans<<'\n';
			}
			else if(o1==0&&o2==1){
				cout<<W2(s)<<'\n';
			}
			else{
				cout<<W1(s,t)<<'\n';
			}
		}	
	}
}
using namespace P1;
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	if(C==1){
		solve1();
		return 0;
	}
	for(int i=1;i<=n;i++)
		work(i);
	cin>>m;
	while(m--){
		cin>>s>>t>>o1>>o2>>r;
		cout<<(h[s][t]<=r)<<'\n';
	}
	return 0;
}