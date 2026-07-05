#include<bits/stdc++.h>
using namespace std;
int c,n,m,dep[100005],st[100005][25],cnt;
vector<int>z[100005];
void dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	st[x][0]=fa;
	for(int i=1;i<=__lg(n);i++){
		st[x][i]=st[st[x][i-1]][i-1];
	}
	for(int i:z[x]){
		if(i==fa)continue;
		dfs(i,x);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=19;i>=0;i--){
		if(dep[x]-(1<<i)>=dep[y]){
			x=st[x][i];
		}
	}
	if(x==y)return x;
	for(int i=19;i>=0;i--){
		if(st[x][i]!=st[y][i]){
			x=st[x][i],y=st[y][i];
		}
	}
	return st[x][0];
}
int dis(int x,int y){
	return dep[x]+dep[y]-2*dep[lca(x,y)];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		z[u].push_back(v);
		z[v].push_back(u);
	}
	if(c==2){
		dfs(1,0);
		cin>>m;
		while(m--){
			int s,t,op1,op2,p;
			cin>>s>>t>>op1>>op2>>p;
			if(!op1&&!op2)cout<<(s==t)<<"\n";
			else if(!op1||!op2)cout<<"1\n";
			else cout<<dis(s,t)+1<<'\n';
		}	
	}
	return 0;
}
/*
2 5
1 2
1 3
2 4
2 5
2
1 4 1 1 1
4 5 1 1 1
*/
