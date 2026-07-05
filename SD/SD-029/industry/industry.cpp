#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=15;
int c;
int n;
int u,v;
int m;
int s,t,x,y,r;
string kong;
struct node{
	string vl;
	int num,flag;
}b[N];
int f[N][N];
vector<int> e[N];
string a[N];
bool cmp(node a,node b){
	return a.vl>b.vl;
}
void dfs1(int p,int u,int fa){
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(v==fa)continue;
		a[p]+=b[v].vl;
		dfs1(p,v,u);
	}
}
void dfs(int u,int fa){
	if(e[u].size()==1&&e[u][0]==fa){
		a[u]+=1;
		b[u].vl+=1;
		b[u].flag=1;
		return ;
	}
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(v==fa)continue;
		dfs(v,u);
	}
	dfs1(u,u,fa);
	sort(a[u].begin(),a[u].end());
	for(int i=a[u].size()-1;i>=0;i--){
		b[u].vl=b[u].vl+a[u][i];
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			a[j]=kong;	
			b[j].vl=kong;
			b[j].num=j;
			b[j].flag=0;
		}
		dfs(i,0);
//		for(int j=1;j<=n;j++){
//			cout<<a[j]<<" ";
//		}
//		cout<<"\n";
		for(int j=1;j<=n;j++){
			if(b[j].flag==1)b[j].vl=kong;
		}
		sort(b+1,b+1+n,cmp);
		for(int j=1;j<=n;j++){
			f[i][b[j].num]=f[i][b[j-1].num];
			if(b[j].vl!=b[j-1].vl)f[i][b[j].num]++;
		}
//			cout<<"\n";
	}
//	for(int i=1;i<=n;i++){
//		for(int j=1;j<=n;j++){
//			cout<<f[i][j]<<" "; 
//		}
//		cout<<"\n"; 
//	}
	cin>>m;
	while(m--){
		cin>>s>>t>>x>>y>>r;
		if(f[s][t]<=r)cout<<1<<"\n";
		else cout<<0<<"\n";
	}
	return 0;
}
