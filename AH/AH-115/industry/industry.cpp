#include<bits/stdc++.h>
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
#define all(vc) vc.begin(),vc.end()
#define SZ(vc) (int)(vc.size())
#define fi first
#define se second
#define ll long long
#define pb push_back
using namespace std;
const int N=1e5+5,M=2005;
int c,n,q,core,fa[N][20],dep[N],dfn[N],l[N],r[N],tot;
int stat[M][M]; bool st[M][M];
bool is_leaf[N];
vector<int>g[N];
void dfs(int x,int fat){
	fa[x][0]=fat,dep[x]=dep[fat]+1,l[x]=++tot,dfn[tot]=x;
	int son=0;
	rep(i,0,SZ(g[x])-1){
		int v=g[x][i];
		if(v==fat)continue;
		dfs(v,x),++son;
	} r[x]=tot,is_leaf[x]=!son;
}
int lca(int u,int v){
	if(u==v)return v;
	if(dep[u]>dep[v])swap(u,v);
	int z=dep[v]-dep[u];
	for(int i=0;z;i++,z/=2)if(z&1)v=fa[v][i];
	if(u==v)return v;
	per(i,19,0)if(fa[u][i]^fa[v][i])u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
int dis(int u,int v){return dep[u]+dep[v]-2*dep[lca(u,v)];}
int rank_juhua(int x,int y){
	if(x==y) return 1;
	if(x==core)return 2;
	else return y==core?2:3;
}
int query_juhua(int s,int t,int ox,int oy,int r){
	vector<int>Sx,Sy;
	if(!ox) Sx.pb(s);
	else{
		if(s==t) Sx.pb(s);
		else if(s==core||t==core) Sx.pb(s),Sx.pb(t);
		else Sx.pb(s),Sx.pb(t),Sx.pb(core);
	}
	if(!oy) Sy.pb(t);
	else{
		if(s==t) Sy.pb(s);
		else if(s==core||t==core) Sy.pb(s),Sy.pb(t);
		else Sy.pb(s),Sy.pb(t),Sy.pb(core);
	}
	int res=0;
	rep(i,0,SZ(Sx)-1)rep(j,0,SZ(Sy)-1) res+=rank_juhua(Sx[i],Sy[j])<=r;
	return res;
}
ll query_r_eq_one(int s,int t,int ox,int oy){
	if(!ox&&!oy)return s==t;
	else if(ox&&oy)return dis(s,t)+1;
	else return 1;
}
void eqonecase(){
	cin>>q;
	rep(i,1,q){
		int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
		cout<<query_r_eq_one(s,t,ox,oy)<<'\n';
	}
}
void juhuacase(){	
	cin>>q;
	core=0;
	rep(i,1,n)if(SZ(g[i])>SZ(g[core]))core=i;
	rep(i,1,q){
		int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
		cout<<query_juhua(s,t,ox,oy,r)<<'\n';
	}
}
vector<pair<int,int> >path;
/*
stat:
0 相等
1 大于
-1 小于
*/
bool cmpp(int x,int y);
int cmp(int x,int y){
	if(x==y)return 0;
	else if(is_leaf[x]&&is_leaf[y])return 0;
	else if(is_leaf[x])return -1;
	else if(is_leaf[y]) return 1;
	if(st[x][y]||st[y][x]){
		if(st[x][y]) return stat[x][y];
		else return -stat[y][x];
	}
	path.pb({x,y});
	st[x][y]=1;
	vector<int>vcx,vcy;
	rep(i,l[x]+1,r[x]) vcx.pb(dfn[i]);
	rep(i,l[y]+1,r[y]) vcy.pb(dfn[i]);
	sort(all(vcx),cmpp); sort(all(vcy),cmpp);
	rep(i,0,min(SZ(vcx),SZ(vcy))-1) {
		int t=cmp(vcx[i],vcy[i]);
		if(t) return stat[x][y]=t;
	}
	int finalt;
	if(SZ(vcx)==SZ(vcy)) finalt=0;
	else if(SZ(vcx)>SZ(vcy)) finalt=1;
	else finalt=-1;
	return stat[x][y]=finalt;
}
int brute_rank(int x,int y){
	tot=0,dfs(x,0);
	int res=1;
	rep(i,1,n)res+=cmp(i,y)==1;
	rep(i,0,SZ(path)-1)st[path[i].fi][path[i].se]=0;
	path.clear();
	return res;
}
int ask(int s,int t,int ox,int oy,int r){
	int res=0; tot=0,dfs(1,0);
	vector<int>Sx,Sy,P;
	if(ox||oy){
		int x=s,y=t;
		while(x^y){
			if(dep[x]>dep[y]) P.pb(x),x=fa[x][0];
			else P.pb(y),y=fa[y][0];
		}
		P.pb(x);
	}
	if(!ox) Sx.pb(s); else Sx=P;
	if(!oy) Sy.pb(t); else Sy=P;
	rep(i,0,SZ(Sx)-1) rep(j,0,SZ(Sy)-1) res+=brute_rank(Sx[i],Sy[j])<=r;
	return res;
}
void brute_case(){
	cin>>q;
	rep(i,1,q){
		int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
		cout<<ask(s,t,ox,oy,r)<<'\n';
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	rep(i,2,n){
		int u,v;cin>>u>>v;
		g[u].pb(v),g[v].pb(u);
	}
	dep[0]=-1,dfs(1,0);
	rep(j,1,19)rep(i,1,n)fa[i][j]=fa[fa[i][j-1]][j-1];
	if(c==1) juhuacase();
	else if(c==2) eqonecase();
	else brute_case();
	return 0;
}
bool cmpp(int x,int y){return cmp(x,y)==1;}
/*
csp-s：t1: 100 -> 30, sum: 324 -> 254
noip：3h all in t2 -> get 0pts
AHOI2026 day1：t2 change two char can get more 15pts
AHOI2026 day2，let me win......
ccf, i love you......
* 希望能够，胜天半子。
...
有点紧张，还有 10min...
总之，会赢的！
*/
