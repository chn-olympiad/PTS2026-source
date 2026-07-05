#include<bits/stdc++.h>
#define int long long
using namespace std;
#define V vector<int>
const int MAXN=1e5+5;
int C,n;V G[MAXN];
namespace s1{
int fa[MAXN],dep[MAXN],rt;
void dfs(int u,int fa1){
	fa[u]=fa1;dep[u]=dep[fa1]+1;
	for(int v:G[u])if(v!=fa1)dfs(v,u);
}
inline V get(int x,int y){
	V fir,sec;
	while(x!=y){
		if(dep[x]>dep[y])fir.push_back(x),x=fa[x];
		else sec.push_back(y),y=fa[y]; 
	}
	fir.push_back(x);reverse(sec.begin(),sec.end());
	for(int x:sec)fir.push_back(x);return fir;
}
inline int f(int x,int y){
	if(n==2){
		if(x==y)return 1;
		else return 2;
	}
	if(x==rt){
		if(y==rt)return 1;
		else return 2;
	}else{
		if(y==x)return 1;
		else if(y==rt)return 2;
		else return 3;
	}
}
inline void solve(){
	dfs(1,0);
	for(int i=1;i<=n;i++)if(G[i].size()==n-1){
		rt=i;break;
	}
	int m;cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		V A=(ox==0?V{s}:get(s,t));
		V B=(oy==0?V{t}:get(s,t));
		int ans=0;
		for(int x:A)for(int y:B)if(f(x,y)<=r)ans++;
		cout<<ans<<"\n"; 
	}
}
}
namespace s2{	
int dfn[MAXN],dfncnt,st[20][MAXN],lg[MAXN],fa[MAXN],dep[MAXN];
void dfs(int u,int fa1){
	dfn[u]=++dfncnt,st[0][dfn[u]]=u;fa[u]=fa1;dep[u]=dep[fa1]+1;
	for(int v:G[u])if(v!=fa1)dfs(v,u);
}
inline int mrg(int x,int y){
	return (dep[x]<dep[y]?x:y);
}
inline void init(){
	dfs(1,0);
	for(int i=2;i<=n;i++)lg[i]=lg[i>>1]+1;
	for(int i=1;(1<<i)<=n;i++)for(int j=1;j+(1<<i)-1<=n;j++){
		st[i][j]=mrg(st[i-1][j],st[i-1][j+(1<<i-1)]);
	}
}
inline int Lca(int x,int y){
	if(x==y)return x;
	x=dfn[x],y=dfn[y];if(x>y)swap(x,y);
	int k=lg[y-x++];
	return fa[mrg(st[k][x],st[k][y-(1<<k)+1])];
}
inline int dis(int x,int y){
	return dep[x]+dep[y]-2*dep[Lca(x,y)];
}
inline void solve(){
	int m;cin>>m;init();
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0){
			if(s==t)cout<<"1\n";
			else cout<<"0\n";
		}else if(ox==1&&oy==1){
			cout<<dis(s,t)+1<<"\n";
		}else{
			cout<<"1\n";
		}
	}
}
}
//namespace s3{
//inline void solve(){
//}
//}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	cin>>C>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	if(!C||C==1)return s1::solve(),0;
	if(!C||C==2)return s2::solve(),0;
}
