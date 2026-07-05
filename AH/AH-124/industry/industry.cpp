#include<bits/stdc++.h>
using namespace std;
const int N=2005;
struct Edge{		
	int v,nxt;
}e[N<<1];
int head[N],en=0;
void add(int u,int v){
	e[++en].v=v;
	e[en].nxt=head[u];
	head[u]=en;
}
int dep[N],f[N][N];
vector<int>v[N];
bool cmp(int a,int b){
	return a>b;
}
void dfs(int u,int fa){
	dep[u]=dep[fa]+1;
	for(int j=head[u];j;j=e[j].nxt){
		int v=e[j].v;
		if(v!=fa){
			dfs(v,u);
		}
	}
}
void dfs2(int now,int u){
	int cnt=0;
	for(int j=head[u];j;j=e[j].nxt){
		int v=e[j].v;
		if(dep[v]>dep[u]){
			cnt++;
			dfs2(now,v);
		}
	}
	if(!cnt){
		v[now].push_back(dep[u]-dep[now]);
	}
}
bool check(int u,int V){
	int x=v[u].size(),y=v[V].size();
	for(int i=0;i<min(x,y);i++){
		if(v[u][i]!=v[V][i]){
			return v[u][i]>v[V][i];
		}
	}
	return x>y;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int n,m,c;
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	for(int rt=1;rt<=n;rt++){
		dfs(rt,0);
		for(int j=1;j<=n;j++){
			vector<int>().swap(v[j]);
		}
		for(int j=1;j<=n;j++){
			dfs2(j,j);
			sort(v[j].begin(),v[j].end(),cmp);
		}
		for(int j=1;j<=n;j++){
			f[rt][j]++;
			for(int i=1;i<=n;i++){
				if(check(i,j)){
					f[rt][j]++;
				}
			}
		}
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(f[s][t]<=r){
			cout<<1<<endl;
		}else{
			cout<<0<<endl;
		}
	}
	return 0;
}
