//余诗琪 GZ-035 贵阳市第三实验中学 
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int mx=1e5+5;
vector<vector<int> >e;
int n,m,c,f[2005][2005];
bool vis[mx];
struct node{
	int id,dis;
	bool operator<(const node&f)const{
		return f.dis<dis;
	}
}p[mx];
void dfs(int x,int g){
	for(auto i:e[x]){
		if(!vis[i]){
			vis[i]=1;
			dfs(i,g);
			p[x].dis+=p[i].dis*2-1;
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	e.resize(n+1);
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for(int i=1;i<=n;i++){
		for(int i=1;i<=n;i++){
			p[i].dis=1;
			vis[i]=0;
			p[i].id=i;
		}
		vis[i]=1;
		dfs(i,i);
		sort(p+1,p+n+1);
		int idx=0;
		for(int j=1;j<=n;j++){
			if(p[j].dis!=p[j-1].dis) idx++;
			f[i][p[j].id]=idx;
		}
	}
	cin>>m;
	int s,t,ox,oy,r;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		if(f[s][t]<=r) cout<<1<<endl;
		else cout<<0<<endl;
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
