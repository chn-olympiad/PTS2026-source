#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
vector<int>g[N];
struct Node{
	int zer,one;
	int id;
	bool operator<(Node const&t)const{
		if(one!=t.one)return one>t.one;
		else return zer>t.zer;
	}
}tr[N];
int cnt;
bool dfs(int u,int fa){
	tr[u].zer=tr[u].one=0;
	if(g[u].size()==1&&fa==g[u][0]){
		tr[u].zer++;
		return false;
	}
	else{
		tr[u].one+=2;
	}
	for(int v:g[u]){
		if(v==fa)continue;
		bool t=dfs(v,u);
		tr[u].zer+=2*tr[v].zer-(!t),tr[u].one+=2*tr[v].one-2*t;
	}
	return true;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n,u,v,m;
	int s,t,ox,oy,r;
	cin>>c;
	cin>>n;
	for(int i=1;i<=n;i++)tr[i].id=i;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		dfs(s,0);
		sort(tr+1,tr+n+1);
		int cnt=0,pm=0;
		for(int i=1;i<=n;i++){
			if(tr[i].zer!=tr[i-1].zer||tr[i].one!=tr[i-1].one)pm++;
			if(pm>r)break;
			if(tr[i].id==t)cnt++;
		}
		cout<<cnt<<'\n';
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