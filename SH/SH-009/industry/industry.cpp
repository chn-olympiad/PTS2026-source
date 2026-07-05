#include<bits/stdc++.h>

using namespace std;

ifstream fin("industry.in");
ofstream fout("industry.out");
#define cin fin
#define cout fout
#define endl '\n'

using ll=long long;
using bint=unsigned __int128;
const int N=3e5+9;
const int lgN=2e1;
const ll modg=(1ll<<61)-1;
const ll Ag=4649,Bg=19260817;
const ll modh=114514191981000001ll;
const ll Ah=13331,Bh=33333331;

vector<int> e[N];
int dep[N],fa[N],qs[N],qt[N],qox[N],qoy[N],qr[N],n,q,Tid;
inline void GetFa(int x){
	dep[x]=dep[fa[x]]+1;
	for(int y:e[x]){
		if(y==fa[x]) continue ;
		fa[y]=x;
		GetFa(y);
	}
}

ll f[N],g[N],h[N],val[N],lf;
int d[N],rk[N],tot;
map<ll,int> id;
vector<int> suc[N],prv[N];
inline int Edge(int x,int y){
	if(!x||!y) return x|y;
	else return fa[y]==x?y+n:x+n+n;
}
inline void GetF(int x,int u){
	int i=Edge(u,x);
	if(f[i]) return ;
	bint sumg=0,sumh=0;
	for(int y:e[x]){
		if(y==u) continue ;
		GetF(y,x);
		sumg+=g[Edge(x,y)];
		sumh+=bint(h[Edge(x,y)])*h[Edge(x,y)]%modh;
	}
	g[i]=(sumg%modg*Ag^Bg)%modg;
	h[i]=(sumh%modh*Ah+Bh)%modh;
	f[i]=g[i]^h[i];
	// cout<<"E: "<<u<<" -> "<<x<<" = "<<f[i]<<endl;
	if(!id[f[i]]){
		id[f[i]]=++tot;
		val[tot]=f[i];
		for(int y:e[x]){
			if(y==u) continue ;
			d[tot]++;
			suc[id[f[Edge(x,y)]]].push_back(tot);
			prv[tot].push_back(id[f[Edge(x,y)]]);
		}
	}
}
using Data=pair<vector<int>,int>;
struct Cmp{
	inline bool operator ()(const Data x,const Data y){
		for(int i=0;i<x.first.size()&&i<y.first.size();i++){
			if(x.first[i]>y.first[i]) return 1;
			if(x.first[i]<y.first[i]) return 0;
		}
		return x.first.size()>y.first.size();
	}
};
inline void Topo(){
	int s=id[Bg^Bh],cnt=0;
	priority_queue<Data,vector<Data>,Cmp> q;
	q.push({{},s});
	while(q.size()){
		int x=q.top().second;
		// cout<<x<<" : ";for(int p:q.top().first) cout<<p<<' ';cout<<endl;
		q.pop();
		rk[x]=++cnt;
		for(int y:suc[x]){
			if(!--d[y]){
				vector<int> tmp(prv[y]);
				for(int &z:tmp) z=rk[z];
				sort(tmp.begin(),tmp.end(),greater<int>());
				q.push({tmp,y});
			}
		}
	}
	for(int i=1;i<=tot;i++) rk[i]=tot-rk[i]+1;
}

vector<int> qry[N];
struct Fenwick{
	int tr[N];
	inline void Add(int x,int k){while(x<=tot) tr[x]+=k,x+=x&-x;}
	inline int Ask(int x){int sum=0;while(x) sum+=tr[x],x&=x-1;return sum;}
}T;

int cf[N],ans[N];
inline void InitCalc(){
	for(int i=1;i<=n;i++){
		cf[i]=fa[i];
		T.Add(rk[id[f[Edge(cf[i],i)]]],1);
	}
}
inline void CalcAns(int x){
	for(int i:qry[x]){
		ans[i]=((T.Ask(rk[id[f[Edge(cf[qt[i]],qt[i])]]]-1)+1)<=qr[i]);
	}
	for(int y:e[x]){
		if(y==fa[x]) continue ;
		T.Add(rk[id[f[Edge(cf[x],x)]]],-1);
		T.Add(rk[id[f[Edge(cf[y],y)]]],-1);
		cf[x]=y,cf[y]=0;
		T.Add(rk[id[f[Edge(cf[x],x)]]],1);
		T.Add(rk[id[f[Edge(cf[y],y)]]],1);
		CalcAns(y);
		T.Add(rk[id[f[Edge(cf[x],x)]]],-1);
		T.Add(rk[id[f[Edge(cf[y],y)]]],-1);
		cf[y]=x,cf[x]=0;
		T.Add(rk[id[f[Edge(cf[x],x)]]],1);
		T.Add(rk[id[f[Edge(cf[y],y)]]],1);
	}
}

int anc[lgN][N];
inline void InitLCA(){
	for(int i=1;i<=n;i++) anc[0][i]=fa[i];
	for(int k=1;k<=__lg(n);k++){
		for(int i=1;i<=n;i++) anc[k][i]=anc[k-1][anc[k-1][i]];
	}
}
inline int LCA(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int k=__lg(n);~k;k--) if(dep[anc[k][x]]>=dep[y]) x=anc[k][x];
	if(x==y) return x;
	for(int k=__lg(n);~k;k--) if(anc[k][x]!=anc[k][y]) x=anc[k][x],y=anc[k][y];
	return fa[x];
}
inline int SumD(int x,int y){
	int lca=LCA(x,y);
	return dep[x]+dep[y]-dep[lca]-dep[fa[lca]];
}

signed main(){
	cin>>Tid;
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	cin>>q;
	for(int i=1;i<=q;i++){
		cin>>qs[i]>>qt[i]>>qox[i]>>qoy[i]>>qr[i];
		qry[qs[i]].push_back(i);
	}
	
	GetFa(1);
	for(int i=1;i<=n;i++) GetF(i,0);
	Topo();

	if(Tid==2){
		InitLCA();

		for(int i=1;i<=q;i++){
			if(qox[i]==0&&qoy[i]==0){
				cout<<(qs[i]==qt[i]?SumD(qt[i],qt[i]):0)<<endl;
			}else if(qox[i]==0) cout<<SumD(qs[i],qs[i])<<endl;
			else if(qoy[i]==0) cout<<SumD(qt[i],qt[i])<<endl;
			else cout<<SumD(qs[i],qt[i])<<endl;
		}
	}else{
		InitCalc();
		CalcAns(1);

		for(int i=1;i<=q;i++) cout<<ans[i]<<endl;
	}

	return 0;
}