#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5,MAXN=2e3+5;
int idx;
int n,m;
vector<int> e[N];
multiset<int> a[MAXN][MAXN];
int f[MAXN][MAXN];
int v0;
void dfs(int u,int fa){
	for(int v : e[u]){
		if(v==fa) continue;
		dfs(v,u);
		for(int x : a[v0][v])
			a[v0][u].insert(x);
	}
	a[v0][u].insert(0);
}
vector<int> temp[MAXN];
bool cmp1(int x,int y){
	return x>y;
}
bool cmp2(vector<int> x,vector<int> y){
	int p=x.size(),q=y.size();
	for(int i=0;i<min(p,q)-1;i++){
		if(x[i]>y[i]) return 1;
		else if(x[i]<y[i]) return 0;
	}
	return p>q;
}
void px(){
	for(int i=1;i<=n;i++){
		temp[i].clear();
		for(int x : a[v0][i])
			temp[i].push_back(x);
		sort(temp[i].begin(),temp[i].end(),cmp1);
		temp[i].push_back(i);
	}
	// for(int i=1;i<=n;i++){
	// 	cout<<"i="<<i<<"\n";
	// 	for(int x : temp[i])
	// 		cout<<x<<" ";
	// 	cout<<"\n";
	// }
	sort(temp+1,temp+n+1,cmp2);
	for(int i=1;i<=n;i++){
		int id=temp[i][temp[i].size()-1];
		f[v0][id]=i;
	}
}
void init(){
	for(v0=1;v0<=n;v0++){
		dfs(v0,0);
		px();
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>idx>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	init();
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(f[s][t]<=r) cout<<1<<"\n";
		else cout<<0<<"\n";
	}
	return 0;
}