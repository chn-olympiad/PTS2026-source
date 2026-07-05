#include<bits/stdc++.h>
using namespace std;
const int N=2e3+5;
struct node{
	vector<int>t;	
}c[N];
int f[N][N],prt[N],n,x,y;
int h[N][N],C;
vector<int>g[N];
int cmp(int a,int b){
	if(f[a][b]!=826) return f[a][b];
	if(c[a].t.size()==0&&c[b].t.size()==0)
		return 0;
	if(c[a].t.size()==0)
		return 1;
	if(c[b].t.size()==0) 
		return -1;
	for(int i=0;i<min(c[a].t.size(),c[b].t.size());i++){
		int x=cmp(c[a].t[i],c[b].t[i]);
		if(x!=0) return f[a][b]=x;
	}
	if(c[a].t.size()>c[b].t.size()) return f[a][b]=1;
	if(c[a].t.size()<c[b].t.size()) return f[a][b]=-1;
	return f[a][b]=0;
}
bool ccp(int x,int y){
	return cmp(x,y)!=1;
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
	dfs(x,0);
	int rak=1,num=-1;
	h[x][x]=1;
	for(int i=0;i<c[x].t.size();i++){
		num++;
		if(i!=0&&c[x].t[i]!=c[x].t[i-1]){
			rak+=num;
			num=0;
		}
		h[x][c[x].t[i]]=rak+1;
	}
	for(int i=1;i<=n;i++)
		c[i].t.clear();
}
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
	return 0;
}