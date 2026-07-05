//我将用剩下的 2h 投资这道宝贵的传统题。 
//【数据删除】的看不懂题，投资取消。 
//【数据删除】的看懂了，但只剩 0.5h 了，会赢吗？ 
//【数据删除】的咋延长比赛时间了，我现在啥也不会要这 15min 有何用啊 
#include<bits/stdc++.h>
#define int long long
using namespace std;
namespace kong{bool st;}
namespace zhu{
int Rhowsen;
namespace A{
int n,u[100100],v[100100],m;
vector<int> ss,tt;
void solve(){
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>u[i]>>v[i];
	}
	int rt=0;
	if(u[1]==u[2]||u[1]==v[2]) rt=u[1];
	else                       rt=v[1];
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		ss.clear();
		tt.clear();
		if(ox==0) ss.push_back(s);
		else{
			if(s==t)       ss.push_back(s);
			else if(s==rt) ss.push_back(rt),ss.push_back(t);
			else if(t==rt) ss.push_back(rt),ss.push_back(s);
			else           ss.push_back(rt),ss.push_back(s),ss.push_back(t);
		}
		if(oy==0) tt.push_back(t);
		else{
			if(s==t)       tt.push_back(t);
			else if(s==rt) tt.push_back(rt),tt.push_back(t);
			else if(t==rt) tt.push_back(rt),tt.push_back(s);
			else           tt.push_back(rt),tt.push_back(s),tt.push_back(t);
		}
		int ans=0;
		for(auto S:ss){
			for(auto T:tt){
				if(S==rt){
					if(T==rt){
						ans+=(1<=r);
					}
					else{
						ans+=(2<=r);
					}
				}
				else{
					if(T==S){
						ans+=(1<=r);
					}
					else if(T==rt){
						ans+=(2<=r);
					}
					else{
						ans+=(3<=r);
					}
				}
			}
		}
		cout<<ans<<"\n";
	}
}
/*
1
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
}
namespace B1{
int n,m,head[100100],tot,fa[100100],siz[100100],son[100100],top[100100],dep[100100];
struct{
	int to,nxt;
}e[200200];
void add(int u,int v){
	e[++tot].to=v;
	e[tot].nxt=head[u];
	head[u]=tot;
}
void dfs1(int x,int f){
	fa[x]=f;
	siz[x]=1;
	dep[x]=dep[f]+1;
	for(int i=head[x];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==f) continue;
		dfs1(v,x);
		siz[x]+=siz[v];
		if(siz[v]>siz[son[x]]) son[x]=v;
	} 
}
void dfs2(int x,int tp){
	top[x]=tp;
	if(!son[x]) return;
	dfs2(son[x],tp);
	for(int i=head[x];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa[x]||v==son[x]) continue;
		dfs2(v,v);
	}
}
int lca(int u,int v){
	while(top[u]!=top[v]){
		if(dep[top[u]]<dep[top[v]]) swap(u,v);
		u=fa[top[u]];
	} 
	if(dep[u]<dep[v]) swap(u,v);
	return v;
}
int dis(int u,int v){
	return dep[u]+dep[v]-2*dep[lca(u,v)]+1;
}
int on(int u,int v,int x){
	int lc=lca(u,v);
	if(lca(x,lc)!=lc) return 0;
	if(lca(x,u)==x||lca(x,v)==v) return 1;
	return 0;
}
void solve(){
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	dfs1(1,0);
	dfs2(1,1);
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0){
			if(oy==0){
				cout<<(s==t)<<'\n';
			}
			else{
				cout<<on(s,t,s)<<"\n";
			}
		}
		else{
			if(oy==0){
				cout<<on(s,t,t)<<"\n";
			}
			else{
				cout<<dis(s,t)<<'\n';
			}
		}
	}
}
}

namespace B3{
int n,m,head[100100],tot,p[100100],sum[100100];
struct{
	int to,nxt;
}e[200200];
void add(int u,int v){
	e[++tot].to=v;
	e[tot].nxt=head[u];
	head[u]=tot;
}
vector<int> ve[100100];
void dfs(int x,int f){
	for(int i=head[x];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==f) continue;
		dfs(v,x);
		for(auto t:ve[v]){
			ve[x].push_back(t);
			sum[x]+=t;
		}
		ve[x].push_back(sum[v]);
		sum[x]+=sum[v];
	}
	if(!sum[x]) sum[x]=1; 
}
void solve(){
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		for(int i=1;i<=n;i++){
			ve[i].clear();
		}
		dfs(s,0);
		for(int i=1;i<=n;i++){
			p[i]=i;
			sort(ve[i].begin(),ve[i].end(),greater<int>());
		}
		int rk=1;
		for(int i=1;i<=n;i++){
//			cout<<i<<"\n";
//			for(int j=0;j<ve[i].size();j++){
//				cout<<ve[i][j]<<' ';
//			}
//			cout<<'\n';
			int szi=ve[i].size(),szt=ve[t].size(),fl=-1;
			for(int j=0;j<min(szi,szt);j++){
				if(ve[i][j]>ve[t][j]){
					fl=1;
					break;
				}
				if(ve[i][j]<ve[t][j]){
					fl=0;
					break;
				}
			}
			if(fl==-1){
				if(szi>szt) fl=1;
				else        fl=0;
			}
			rk+=fl;
		}
		cout<<(rk<=r)<<'\n';
	}
}
/*
5
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
10
9 6 0 0 8
7 2 0 0 10
4 3 0 0 10
9 10 0 0 1
8 10 0 0 3
10 1 0 0 10
8 6 0 0 3
7 5 0 0 6
10 9 0 0 10
4 9 0 0 2

*/
}
string main(){
//	system("fc my.out industry11.ans");
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>Rhowsen;
	if(Rhowsen==1){//+4 pts
		A::solve();
	}
	if(Rhowsen==2){//+4 pts
		B1::solve();
	}
	if(Rhowsen==5||Rhowsen==6){//+8pts（存疑） 
		B3::solve();
	}
	return "追忆大战青年选手";
}
}
namespace kong{bool ed;double MB(){return (&st-&ed)/1048576.0;}}
signed main(){
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(0);
	cerr<<zhu::main()<<'\n'<<kong::MB()<<'\n';
	return 0;
}
