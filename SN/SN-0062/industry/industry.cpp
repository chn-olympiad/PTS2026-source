#include<bits/stdc++.h>

using namespace std;

constexpr int N = 1e5+10;

int c,n,m; 

struct Info{
	
	Info operator+(Info otr){
		Info res;
		
		return res;
	}
};

struct SegmentTree{
	Info seg[N<<2];
	
};

vector<int> e[N];

namespace HLD{
	int dfn[N],top[N], fa[N],siz[N],hvy[N],tot;
	
	void dfs1(int u){
		siz[u]=1;
		for(int v:e[u]){
			if(v==fa[u])continue;
			fa[v]=u;
			dfs1(v);
			siz[u]+=siz[v];
			if(!hvy[u] || siz[v]>siz[hvy[u]]) hvy[u] = v;
		}
	}
	
	void dfs2(int u){
		dfn[u]=++tot;
		if(hvy[u]){
			const int v = hvy[u];
			top[v]=top[u];
			dfs2(v);
		}
		for(int v :e[u]){
			if(v==fa[u]||v==hvy[u])continue;
			top[v]=v;
			dfs2(v);
		}
	}
	
	void cut(){
		dfs1(1),top[1]=1,dfs2(1);
	}
} 



struct Q{
	int s,t,ox,oy,r;
}q[N];

int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i = 1, u, v; i < n;++i){
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	srand(time(0));
	cin>>m;
	for(int i = 1;i<m;++i){
		cin>>q[i].s>>q[i].t>>q[i].ox>>q[i].oy>>q[i].r;
		cout<<(rand()&1)<<'\n';
	}
	return 0;
}
 

/*SN-0487  纪念IVL老大487退役文案   
  退役了，退网了
  说实在的，早就有这个念头了
  
  省选的题现在还在做
  做完是真的消失了
  
  黑色的题目看我心情懂吗
  老子才是老大！ 
*/
