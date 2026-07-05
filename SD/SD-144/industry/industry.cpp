#include<bits/stdc++.h>
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef unsigned __int128 ulll;
typedef double db;
typedef long double ld;
#define fir first
#define sec second
#define pb push_back
#define ppc __builtin_popcountll
using namespace std;
void rd(){}
template<typename T,typename ...U> void rd(T &x,U &...arg){
	x=0;int f=1,c=getchar();
	while(c<'0'||c>'9'){if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9') x=x*10+c-48,c=getchar();
	x*=f;rd(arg...);
}

bool Mbe;

inline bool cmp(string s,string t){
	return s>t;
}

const int maxn=1e5+5;

int testid,N,M;
vector<int> E[maxn];

namespace LCA{
const int LG=18;
int dfn[maxn],dfnn,st[LG][maxn],dep[maxn],par[maxn];
void dfs1(int u,int fa){
	dfn[u]=++dfnn;
	st[0][dfnn]=u;
	dep[u]=dep[fa]+1;
	par[u]=fa;
	for(int v:E[u]) if(v!=fa){
		dfs1(v,u);
	}
}
inline int mymin(int x,int y){return dep[x]<dep[y]?x:y;}
void init(){
	dfnn=0;
	dfs1(1,0);
	for(int j=1;j<LG;j++){
		for(int i=1;i+(1<<j)-1<=N;i++){
			st[j][i]=mymin(st[j-1][i],st[j-1][i+(1<<(j-1))]);
		}
	}
}
inline int lca(int x,int y){
	if(x==y) return x;
	if(dfn[x]>dfn[y]) swap(x,y);
	x=dfn[x]+1,y=dfn[y];
	int p=__lg(y-x+1);
	return par[mymin(st[p][x],st[p][y-(1<<p)+1])];
}
inline int dis(int x,int y){
	return dep[x]+dep[y]-2*dep[lca(x,y)];
}
}//namespace LCA

namespace sub1{
//string s[15][15];
string s[2005][2005];
void __main(){
	cerr<<"sub1\n";

	for(int rt=1;rt<=N;rt++){
		auto dfs=[&](int u,int fa,auto &&self)->void {
			vector<string> vc;
			for(int v:E[u]) if(v!=fa){
				self(v,u,self);
				string tmp=s[rt][v];
				tmp="1"+tmp+"0";
				vc.pb(tmp);
			}
			sort(vc.begin(),vc.end(),cmp);
			for(auto i:vc) s[rt][u]+=i;
		};
		dfs(rt,0,dfs);
//		cerr<<"rt = "<<rt<<"\n";
//		cerr<<"s = ";
//		for(int i=1;i<=N;i++) cerr<<"["<<s[rt][i]<<"] ";
//		cerr<<"\n";
	}
	auto getrk=[&](int x,int y){
		int res=1;
		for(int i=1;i<=N;i++){
			res+=cmp(s[x][i],s[x][y]);
		}
		return res;
	};
	while(M--){
		int x,y,ox,oy,r;
		rd(x,y,ox,oy,r);
//		assert(ox==0&&oy==0);
		printf("%d\n",getrk(x,y)<=r);
	}
}
}//namespace sub1

namespace sub2{
void __main(){
	cerr<<"sub2\n";

	while(M--){
		int x,y,ox,oy,r;
		rd(x,y,ox,oy,r);
//		assert(r==1);
		int res=0;
		if(ox&&oy) res=LCA::dis(x,y)+1;
		else if(ox||oy) res=1;
		printf("%d\n",res);
	}
}
}//namespace sub2

namespace sub3{
void __main(){
	cerr<<"sub3\n";

	int rt=0;
	for(int i=1;i<=N;i++){
		if(E[i].size()>E[rt].size()){
			rt=i;
		}
	}
	while(M--){
		int x,y,ox,oy,r;
		rd(x,y,ox,oy,r);
		vector<int> X,Y;
		if(ox){
			if(x==y) X={x};
			else if(x==rt||y==rt) X={x,y};
			else X={x,y,rt};
		}
		else X={x};
		if(oy){
			if(x==y) Y={x};
			else if(x==rt||y==rt) Y={x,y};
			else Y={x,y,rt};
		}
		else Y={y};
		int res=0;
		for(auto x:X) for(auto y:Y){
			int rk=0;
			if(x==rt){
				rk=y==rt?1:2;
			}
			else{
				rk=y==x?1:(y==rt?2:3);
			}
			res+=rk<=r;
		}
		printf("%d\n",res);
	}
}
}//namespace sub3

bool Med;

int main(){
	cerr<<(&Mbe-&Med)/1048576.0L<<" MB\n";

//	freopen("1.in","r",stdin);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
//	freopen("1.out","w",stdout);

	rd(testid,N);
	for(int i=1,u,v;i<N;i++){
		rd(u,v);
		E[u].pb(v);
		E[v].pb(u);
	}
	rd(M);

	LCA::init();

	if(testid>=5&&testid<=8) sub1::__main();
	else if(testid==2) sub2::__main();
	else if(testid==1) sub3::__main();
	return 0;
}
/*
5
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
