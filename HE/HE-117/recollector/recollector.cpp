#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5050;
const int mod=998244353;
int c,t,cnt;
int n;
int u,v;
int vis[N],root[N],k[N];
int fa[N];
vector<int>G[N];
vector<int>q[N];
vector<int>kid[N];
void dfs(int x,int z){
	for(auto nxt:G[x]){
		if(!vis[nxt]){
			vis[nxt]=1;
			fa[nxt]=x;
			root[x]++;
			kid[x].push_back(nxt);
			q[z+1].push_back(nxt);
			dfs(nxt,z+1);
		}
	}
}
double p[N],s[N];
void get_p(int x){
	for(auto o:q[x]){
		for(auto nxt:kid[o]){
			k[o]+=k[nxt];
		}
		if(k[o]==0) k[o]=1;
	}
}
void solved(){
	memset(fa,0,sizeof(fa));
	memset(root,0,sizeof(root));
	memset(vis,0,sizeof(vis));
	bool r=true;
	cin>>n;
	for(int i=1;i<=n;i++){
		G[i]={};
		q[i]={};
		kid[i]={};
	}
	for(int i=1;i<n;i++){
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	q[1].push_back(1);
	fa[1]=0;
	vis[1]=1;
	dfs(1,1);
	for(int i=1;i<=n;i++){
		if(root[i]>1) r=false;
	}
	if(r==true){
		cout<<0<<'\n';
		return;
	} 
	cnt=0;
	for(int i=1;i<=n;i++){
		if(q[i].size()==0) break;
		else cnt++;
	}
	p[1]=1;
	for(auto o:q[cnt]){
		k[o]=1;
	}
	for(int i=cnt-1;i>=1;i--){
		get_p(i);
	}
	for(int i=1;i<=cnt;i++){
		for(auto o:q[i]){
			p[o]=k[o]/k[fa[o]]*1.0;
		}
	}
	s[1]=0;
//	for(int i=2;i<=n;i++){
//		for(int j=0;j<=n;j++){
//			
//		}
//	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		solved();
	}
	return 0;
} 
