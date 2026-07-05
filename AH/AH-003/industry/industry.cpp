#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define chkmin(a,b) a=min(a,b)
#define chkmax(a,b) a=max(a,b)
using namespace std;
const int M=2005,N=1e5+5;
int Testid,T;
int n,m;
vector<int> to[N];
string va[M];
vector<string> q;
void get(int u,int fa){
	q.pb(va[u]);
	for(int v:to[u])if(v!=fa){
		get(v,u);
	}
}
void dfs(int u,int fa){
	va[u]="";
	for(int v:to[u])if(v!=fa){
		dfs(v,u);
	}
	q.clear(); q.shrink_to_fit();
	for(int v:to[u])if(v!=fa){
		q.pb(va[v]);
		//get(v,u);
	}
	sort(q.begin(),q.end());
	va[u]="(";
	for(auto s:q)va[u]+=s;
	va[u].pb(')');
}
void dfsw(int u,int fa){
	va[u]="";
	for(int v:to[u])if(v!=fa){
		dfsw(v,u);
	}
	q.clear(); q.shrink_to_fit();
	for(int v:to[u])if(v!=fa){
		get(v,u);
	}
	sort(q.begin(),q.end());
	va[u]="(";
	for(auto s:q)va[u]+=s;
	va[u].pb(')');
}
int calc(int s,int t){
	dfs(s,0);
	int res=1;
	for(int i=1;i<=n;i++){
		if(va[i]<va[t])res++;
	}
	return res;
}
int calcw(int s,int t){
	dfsw(s,0);
	int res=1;
	for(int i=1;i<=n;i++){
		if(va[i]<va[t])res++;
	}
	return res;
}
void solveAw(){
	cin>>n;
	for(int i=1;i< n;i++){
		int u,v; cin>>u>>v;
		to[u].pb(v),to[v].pb(u);
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		int f=calcw(s,t);
		if(f<=r)cout<<1<<endl;
		else cout<<0<<endl;
	}
}
void solveA(){
	cin>>n;
	for(int i=1;i< n;i++){
		int u,v; cin>>u>>v;
		to[u].pb(v),to[v].pb(u);
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		int f=calc(s,t);
		if(f<=r)cout<<1<<endl;
		else cout<<0<<endl;
	}
}
int fa[20][N];
int dep[N];
void dfs1(int u){
	for(int i=1;i<20;i++){
		fa[i][u]=fa[i-1][fa[i-1][u]];
	}
	for(int v:to[u])if(v!=fa[0][u]){
		fa[0][v]=u; dep[v]=dep[u]+1;
		dfs1(v);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=19;~i;i--)if(dep[fa[i][x]]>=dep[y])x=fa[i][x];
	if(x==y)return x;
	for(int i=19;~i;i--)if(fa[i][x]!=fa[i][y])x=fa[i][x],y=fa[i][y];
	return fa[0][x];
}
int len(int s,int t){
	return dep[s]+dep[t]-2*dep[lca(s,t)]+1;
}
void solveB(){
	cin>>n;
	for(int i=1;i< n;i++){
		int u,v; cin>>u>>v;
		to[u].pb(v),to[v].pb(u);
	}
	dep[1]=1; dfs1(1);
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0 && oy==0){
			cout<<(s==t)<<endl;
		}
		else if(ox==1 && oy==1){
			cout<<len(s,t)<<endl;
		}
		else cout<<1<<endl;
	}
}
int root;
int F(int x,int y){
	if(x==root){
		if(y==root)return 1;
		return 2;
	}
	if(y==x)return 1;
	if(y==root)return 2;
	return 3;
}
vector<int> cha(int x,int y){
	vector<int> res;
	if(x==y){res.pb(x); return res;}
	res.pb(root);
	if(x!=root)res.pb(x);
	if(y!=root)res.pb(y);
	return res;
}
void solveC(){
	cin>>n;
	for(int i=1;i< n;i++){
		int u,v; cin>>u>>v;
		to[u].pb(v),to[v].pb(u);
	}
	root=1;
	for(int i=1;i<=n;i++)if(to[i].size()!=1)root=i;
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		vector<int> sl=ox?cha(s,t):cha(s,s);
		vector<int> sr=oy?cha(s,t):cha(t,t);
		int res=0;
		for(int x:sl)for(int y:sr){
			if(F(x,y)<=r)res++;
		}
		cout<<res<<endl;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>Testid;
	if(5<=Testid && Testid<=6)solveAw();
	if(7<=Testid && Testid<=8)solveA();
	if(Testid==2)solveB();
	if(Testid==1)solveC();
	return 0;
}
