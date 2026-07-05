#include<bits/stdc++.h>
#define int long long
#define F(i,l,r) for(int i=l; i<=r; ++i)
using namespace std;
const int N=1e5+50,INF=0x3f3f3f3f3f3f3f3f;

int C,n,m;
int S,T,ox,oy,R;
int sb1_rt,root;
vector<int> g[N];
set<int> lef,X,Y,pat;

void init_Sub1(){
	F(i,1,n) if(g[i].size()>g[sb1_rt].size()) sb1_rt=i;
}
inline void Sub1(){
	int rt=sb1_rt, ans=0;
	X.clear(), Y.clear();
	X.insert(S), Y.insert(T);
	if(ox) X.insert(rt), X.insert(T);
	if(oy) Y.insert(rt), Y.insert(S);
	for(int x:X) for(int y:Y){
		if(x==rt){
			if(y==rt) ans++;		//f(rt,rt)=1
			else ans+=(R>=2);		//f(rt,x)=2
		}else{
			if(y==x) ans++;			//f(x,x)=1
			else if(y==rt) ans+=(R>=2);//f(x,rt)=2
			else ans+=(R>=3);		//f(x,y)=3
		}
	}
	cout<<ans<<'\n';
}

int dep[N];
int fa[20][N], lg2[N];
void DFS(int u,int fat){
	fa[0][u]=fat, dep[u]=dep[fat]+1;
	F(i,1,19) fa[i][u]=fa[i-1][fa[i-1][u]];
	for(int v:g[u]) if(v!=fat) DFS(v,u);
}
void init_leaf(){
	F(i,1,n) if(g[i].size()==1) lef.insert(i);
	F(i,1,n) if(g[i].size()!=1){ root=i; break; }
	F(i,2,N-50) lg2[i]=lg2[i>>1]+1;
	DFS(root,0);
}
inline int LCA(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=19; i>=0; --i) if(dep[fa[i][x]]>=dep[y]) x=fa[i][x];
	if(x==y)return x;
	for(int i=19; i>=0; --i) if(fa[i][x]!=fa[i][y]) x=fa[i][x],y=fa[i][y];
	return fa[0][x];
}
inline void Sub2(){
	X.clear(), Y.clear();
	X.insert(S), Y.insert(T);
	if(ox+oy==0) cout<<(S==T)<<'\n';
	else if(ox+oy==2) cout<<dep[S]+dep[T]-2*dep[LCA(S,T)]+1<<'\n';
	else cout<<"1\n";
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	cin>>C>>n;
	F(i,2,n){
		int u,v; cin>>u>>v;
		g[u].push_back(v), g[v].push_back(u);
	}
	if(C==1) init_Sub1();
	if(C==2) init_leaf();
	cin>>m;
	F(cas,1,m){
		cin>>S>>T>>ox>>oy>>R;
		if(C==1) Sub1();
		else if(C==2) Sub2();
	}
	
	return 0;
}
/*
ÏÔÈ»ÓÐ f(x,x)=1, f(x,y)>1
*/
