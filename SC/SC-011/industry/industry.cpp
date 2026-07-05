#include<bits/stdc++.h>
#define pb emplace_back

using namespace std;

const int N=2e5+10;
int n,m,father[N];basic_string < int > v[N];

inline void Flower(){
	int rt=1;for(int i=1;i<=n;++i) if(v[i].size()>1) rt=i;
	auto Ask=
	[rt](int x,int y,int r){
		if(x==y) return true;
		if(x==rt) return r>=2;
		if(y==rt) return r>=2;
		return r>=3;
	};
	while(m--){
		int s,t,ox,oy,r,res=0;cin>>s>>t>>ox>>oy>>r;
		if(s==t) cout << Ask(s,t,r) << '\n';
		else {
			vector < int > p;p.pb(rt);
			vector < int > S;S.pb(s);
			vector < int > T;T.pb(t);
			if(s!=rt) p.pb(s);
			if(t!=rt) p.pb(t);
			for(int x:(ox?p:S)) for(int y:(oy?p:T)) res+=Ask(x,y,r);
			cout << res << '\n';
		}
	}
}
typedef unsigned long long ull;
const ull pw=1e6+7,b=13;
basic_string < int > sub[N],son[N];
basic_string < ull > pre[N];
int id[N],idx,rev[N];
int rk[2010][2010],ID[N],szz[N];
ull h[N];

inline int In(int x,int y){return ID[x]<=ID[y]&&ID[y]<=ID[x]+szz[x]-1;}
inline int comp(int x,int y){
	if(h[x]==h[y]) return 0;
	if(In(x,y)) return 1;
	if(In(y,x)) return -1;
	int sz=min(sub[x].size(),sub[y].size());
	for(int i=0;i<sz;++i){
		int fg=comp(sub[x][i],sub[y][i]);
		if(fg) return fg;
	}
	if(sub[x].size()==sub[y].size()) return 0;
	if(sub[x].size()>sub[y].size()) return 1;
	return -1;
}
void dfs(int x,int y){
	szz[x]=1;ID[x]=++idx;h[x]=b;son[x].clear();for(int i:v[x]) if(i!=y) dfs(i,x),son[x]+=son[i],szz[x]+=szz[i];
	sort(son[x].begin(),son[x].end(),[](int x,int y){return comp(x,y)>0;});
	pre[x].clear();sub[x]=son[x];son[x]+=x;for(int i:sub[x]) pre[x]+=(h[x]=h[x]*pw+h[i]);
}
inline void force(){
	for(int i=1;i<=n;++i){
		for(int j=1;j<=n;++j) id[j]=j;
		idx=0;dfs(i,0);sort(id+1,id+1+n,[](int x,int y){return comp(x,y)>0;});rk[i][id[1]]=1;
		for(int j=2;j<=n;++j) rk[i][id[j]]=(comp(id[j],id[j-1])!=0?j:rk[i][id[j-1]]);
//		if(i==18){
//			for(int j=1;j<=n;++j) cout << rk[i][j] << ' ';
//			cout << '\n';
//		}
	}
	while(m--){
		int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
		cout << (rk[s][t]<=r) << '\n';
	}
}
int dep[N],top[N],sons[N];
void dfs1(int x,int y){
	szz[x]=1;dep[x]=dep[father[x]=y]+1;
	for(int i:v[x]) if(i!=y){
		dfs1(i,x),szz[x]+=szz[i];
		(szz[sons[x]]<szz[i])&&(sons[x]=i);
	}
}
void dfs2(int x,int topf){
	top[x]=topf;if(sons[x]) dfs2(sons[x],topf);
	for(int i:v[x]) if(!top[i]) dfs2(i,i);
}
inline int LCA(int x,int y){
	while(top[x]!=top[y]) dep[top[x]]>dep[top[y]]?x=father[top[x]]:y=father[top[y]];
	return dep[x]<dep[y]?x:y;
}
inline int dist(int x,int y){return dep[x]+dep[y]-(dep[LCA(x,y)]<<1)+1;}
inline void R1(){
	dfs1(1,0);dfs2(1,1);
	while(m--){
		int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
		if(ox&&oy) cout << dist(s,t) << '\n';
		else if(ox||oy) cout << 1 << '\n';
		else cout << (s==t) << '\n';
	}
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int cas;cin>>cas>>n;
	for(int i=1,x,y;i<n;++i){
		cin>>x>>y;v[x]+=y;v[y]+=x;
	}
	cin>>m;
	if(cas==1) return Flower(),0;
	if(cas==2) return R1(),0;
	if(cas>=5&&cas<=8) return force(),0;
	return 0;
}